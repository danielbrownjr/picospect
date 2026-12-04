#!/usr/bin/env python3
"""Prepare a pinned, compile-only GEEK source tree in a new directory.

No downloads, device access, build, or edits to dependency checkouts.
Python 3.12+ (tarfile data filter). The generated image must not be flashed.
"""
import argparse
import io
import json
from pathlib import Path
import shutil
import subprocess
import tarfile
import tempfile

ROOT = Path(__file__).resolve().parents[1]
LOCK = json.loads((ROOT / "dependencies.json").read_text())


def git(repo, *args):
    return subprocess.check_output(["git", "-C", str(repo), *args])


def check_pin(repo, key):
    repo = repo.resolve(strict=True)
    if Path(git(repo, "rev-parse", "--show-toplevel").decode().strip()).resolve() != repo:
        raise ValueError(f"{key}: not an independent checkout root")
    head = git(repo, "rev-parse", "HEAD").decode().strip()
    if head != LOCK[key]["commit"]:
        raise ValueError(f"{key}: expected {LOCK[key]['commit']}, got {head}")
    if git(repo, "status", "--porcelain", "--untracked-files=all"):
        raise ValueError(f"{key}: checkout must be clean")
    return repo


def archive(repo, destination, key):
    data = git(repo, "archive", "--format=tar", LOCK[key]["commit"])
    destination.mkdir(parents=True, exist_ok=True)
    with tarfile.open(fileobj=io.BytesIO(data), mode="r:") as tar:
        tar.extractall(destination, filter="data")


def replace_once(text, old, new):
    if text.count(old) != 1:
        raise ValueError(f"expected exactly one patch anchor: {old[:100]!r}")
    return text.replace(old, new, 1)


def patch(path, old, new):
    original = path.read_text(encoding="utf-8")
    path.write_text(replace_once(original, old, new), encoding="utf-8")


def prepare(upstream, sdk, output):
    upstream = check_pin(upstream, "debugprobe")
    sdk = check_pin(sdk, "pico_sdk")
    freertos = check_pin(upstream / "freertos", "freertos")
    check_pin(sdk / LOCK["tinyusb"]["path"], "tinyusb")
    output = output.absolute()
    if output.exists() or output.is_symlink():
        raise ValueError("output must be a new directory")
    output.parent.mkdir(parents=True, exist_ok=True)
    # All edits occur in staging; failed patch anchors never leave a usable tree.
    with tempfile.TemporaryDirectory(prefix=".picospectre-", dir=output.parent) as tmp:
        stage = Path(tmp) / "source"
        archive(upstream, stage, "debugprobe")
        archive(freertos, stage / "freertos", "freertos")
        (stage / "boards").mkdir()
        shutil.copyfile(ROOT / "boards/picospectre_geek.h",
                        stage / "boards/picospectre_geek.h")
        shutil.copyfile(ROOT / "overlay/board_picospectre_config.h",
                        stage / "include/board_picospectre_config.h")
        shutil.copyfile(ROOT / "overlay/clock_policy.h",
                        stage / "include/clock_policy.h")
        patch(stage / "include/board_config.h",
              "#if defined(RASPBERRYPI_DEBUG_PROBE)",
              '#if defined(PICOSPECTRE_GEEK)\n#include "board_picospectre_config.h"\n#elif defined(RASPBERRYPI_DEBUG_PROBE)')
        patch(stage / "CMakeLists.txt",
              'set(PICO_BOARD debug_probe CACHE STRING "Board type")',
              'set(PICO_BOARD picospectre_geek CACHE STRING "Board type")\n'
              'if(NOT PICO_BOARD STREQUAL "picospectre_geek")\n'
              '    message(FATAL_ERROR "Only the Picospectre GEEK board is supported")\n'
              'endif()\n'
              'list(APPEND PICO_BOARD_HEADER_DIRS "${CMAKE_CURRENT_LIST_DIR}/boards")\n'
              'set(PICO_NO_PICOTOOL 1 CACHE BOOL "Offline build" FORCE)\n'
              'set(PICO_SDK_FETCH_FROM_GIT OFF CACHE BOOL "No fetch" FORCE)')
        # Build identity is deterministic and independent of enclosing Git tree.
        (stage / "get-version.sh").write_text(
            '#!/bin/sh\nset -eu\nmkdir -p generated/probe\n'
            'printf \'%s\\n\' \'#ifndef _PROBE_VERSION_H\' '
            '\'#define _PROBE_VERSION_H\' '
            '\'#define PROBE_VERSION "Picospectre-M1A-262f962"\' '
            '\'#endif\' > generated/probe/version.h\n', encoding="utf-8")
        # Offline-only identity: reserved invalid zero IDs, NOT a USB allocation.
        # USB initialization is prevented at runtime in this first board slice.
        patch(stage / "src/usb_descriptors.c", ".idVendor           = 0x2E8A, // Pi",
              ".idVendor           = 0x0000, // invalid: offline build only")
        patch(stage / "src/usb_descriptors.c", ".idProduct          = 0x000c, // CMSIS-DAP Debug Probe",
              ".idProduct          = 0x0000, // invalid: offline build only")
        patch(stage / "src/usb_descriptors.c", '"Raspberry Pi", // 1: Manufacturer',
              '"Picospectre", // 1: Manufacturer')
        # Retain all upstream code for link inspection, but fail closed before
        # board_init, UART mux, DAP setup, USB attach or task creation.
        patch(stage / "src/main.c", "int main(void) {",
              "static volatile const bool offline_only = true;\n"
              "int main(void) {\n"
              "    if (offline_only) {\n"
              "        const uint pins[] = {2, 3, 4, 5};\n"
              "        for (uint i = 0; i < 4; ++i) {\n"
              "            gpio_init(pins[i]);\n"
              "            gpio_set_dir(pins[i], GPIO_IN);\n"
              "            gpio_disable_pulls(pins[i]);\n"
              "        }\n"
              "        for (;;) tight_loop_contents();\n"
              "    }")
        # Remove default stdio UART ownership from even the non-executed path.
        patch(stage / "src/main.c", "    stdio_uart_init();\n", "")
        # Avoid optional PIO/DMA autobaud activation in M1.
        patch(stage / "src/cdc_uart.c",
              "    if (!autobaud_running)\n      autobaud_start();\n    return;",
              "    /* Autobaud is outside M1. */\n    return;")
        # Initial transport UART mux must not drive TX merely at initialization.
        # Full DTR, suspend, abort and reconnect lifecycle is a separate gate.
        patch(stage / "src/cdc_uart.c",
              "    gpio_set_function(PROBE_UART_TX, GPIO_FUNC_UART);",
              "    gpio_init(PROBE_UART_TX);\n    gpio_set_dir(PROBE_UART_TX, GPIO_IN);\n"
              "    gpio_disable_pulls(PROBE_UART_TX);")
        patch(stage / "src/cdc_uart.c",
              "    gpio_set_pulls(PROBE_UART_TX, 1, 0);\n", "")
        # Apply direct Hz clock integration to pinned upstream.
        patch(stage / "src/probe.c",
              "#include \"probe.h\"",
              "#include \"probe.h\"\n#include \"clock_policy.h\"")
        patch(stage / "src/probe.c",
              "void probe_set_swclk_freq(uint freq_khz) {\n        uint clk_sys_freq_khz = clock_get_hz(clk_sys) / 1000;\n        probe_info(\"Set swclk freq %dKHz sysclk %dkHz\\n\", freq_khz, clk_sys_freq_khz);\n        // Round up (otherwise fast swclks get faster)\n        uint32_t divider = (((clk_sys_freq_khz + freq_khz - 1)/ freq_khz) + 3) / 4;\n        if (divider == 0)\n            divider = 1;\n        if (divider > 65535)\n            divider = 65535;\n\n        pio_sm_set_clkdiv_int_frac(pio0, PROBE_SM, divider, 0);\n}\n",
              "/* One owner: the DAP worker. Retain requested Hz while disconnected.\n * The fixed system clock is a prerequisite; no runtime clock scaling. */\nstatic uint32_t requested_swclk_hz = 1000000u;\nstatic uint16_t swclk_divider;\nstatic void probe_wait_idle(void);\n\nbool probe_set_swclk_hz(uint32_t hz) {\n    uint16_t div;\n    if (!picospectre_clock_divider(clock_get_hz(clk_sys), hz, &div))\n        return false;\n    if (probe.initted && div != swclk_divider) {\n        /* Drain queued commands before changing their timing. */\n        probe_wait_idle();\n        pio_sm_set_clkdiv_int_frac(pio0, PROBE_SM, div, 0);\n        swclk_divider = div;\n    }\n    requested_swclk_hz = hz;\n    return true;\n}\n\nuint32_t probe_get_swclk_hz(void) {\n    return probe.initted && swclk_divider\n        ? clock_get_hz(clk_sys) / (4u * swclk_divider) : 0u;\n}\n")
        patch(stage / "src/probe.c",
              "        // Set up divisor\n        probe_set_swclk_freq(1000);",
              "        // Apply the last accepted request, including one made before Connect.\n        uint16_t div;\n        if (!picospectre_clock_divider(clock_get_hz(clk_sys),\n                                      requested_swclk_hz, &div)) {\n            pio_remove_program(pio0, &probe_program, probe.offset);\n            probe_gpio_deinit();\n            return;\n        }\n        pio_sm_set_clkdiv_int_frac(pio0, PROBE_SM, div, 0);\n        swclk_divider = div;")
        patch(stage / "src/probe.h",
              "void probe_set_swclk_freq(uint freq_khz);",
              "bool probe_set_swclk_hz(uint32_t hz);\nuint32_t probe_get_swclk_hz(void);")
        patch(stage / "src/sw_dp_pio.c",
              "/* Slight hack - we're not bitbashing so we need to set baudrate off the DAP's delay cycles.\n * Ideally we don't want calls to udiv everywhere... */\n#define MAKE_KHZ(x) (CPU_CLOCK / (2000 * ((x) + 1)))\nvolatile uint32_t cached_delay = 0;\n\n",
              "/* Clock is set directly in Hz by DAP_SWJ_Clock. */\n\n")
        patch(stage / "include/DAP_config.h",
              "extern volatile uint32_t cached_delay;\n__STATIC_INLINE void PORT_SWD_SETUP (void) {\n  probe_init();\n  cached_delay = 0;\n}",
              "__STATIC_INLINE void PORT_SWD_SETUP (void) {\n  probe_init();\n}")
        patch(stage / "CMSIS_DAP/CMSIS/DAP/Firmware/Source/DAP.c",
              "static uint32_t DAP_SWJ_Clock(const uint8_t *request, uint8_t *response) {\n#if ((DAP_SWD != 0) || (DAP_JTAG != 0))\n  uint32_t clock;\n  uint32_t delay;\n\n  clock = (uint32_t)(*(request+0) <<  0) |\n          (uint32_t)(*(request+1) <<  8) |\n          (uint32_t)(*(request+2) << 16) |\n          (uint32_t)(*(request+3) << 24);\n\n  if (clock == 0U) {\n    *response = DAP_ERROR;\n    return ((4U << 16) | 1U);\n  }\n\n  if (clock >= MAX_SWJ_CLOCK(DELAY_FAST_CYCLES)) {\n    DAP_Data.fast_clock  = 1U;\n    DAP_Data.clock_delay = 1U;\n  } else {\n    DAP_Data.fast_clock  = 0U;\n\n    delay = ((CPU_CLOCK/2U) + (clock - 1U)) / clock;\n    if (delay > IO_PORT_WRITE_CYCLES) {\n      delay -= IO_PORT_WRITE_CYCLES;\n      delay  = (delay + (DELAY_SLOW_CYCLES - 1U)) / DELAY_SLOW_CYCLES;\n    } else {\n      delay  = 1U;\n    }\n\n    DAP_Data.clock_delay = delay;\n  }\n\n  *response = DAP_OK;\n#else\n  *response = DAP_ERROR;\n#endif\n\n  return ((4U << 16) | 1U);\n}\n\n\n",
              "static uint32_t DAP_SWJ_Clock(const uint8_t *request, uint8_t *response) {\n  uint32_t clock = (uint32_t)request[0] |\n                   ((uint32_t)request[1] << 8) |\n                   ((uint32_t)request[2] << 16) |\n                   ((uint32_t)request[3] << 24);\n  *response = probe_set_swclk_hz(clock) ? DAP_OK : DAP_ERROR;\n  return ((4U << 16) | 1U);\n}\n\n\n")
        path = stage / "src/sw_dp_pio.c"
        text = path.read_text(encoding="utf-8")
        old = "  if (DAP_Data.clock_delay != cached_delay) {\n    probe_set_swclk_freq(MAKE_KHZ(DAP_Data.clock_delay));\n    cached_delay = DAP_Data.clock_delay;\n  }\n"
        if text.count(old) != 3:
            raise ValueError("expected three legacy clock cache sites")
        path.write_text(text.replace(old, ""), encoding="utf-8")
        (stage / "PICOSPECTRE-OFFLINE-ONLY.txt").write_text(
            "Compile/link inspection only. Invalid USB IDs; no USB startup. "
            "Do not flash or distribute as firmware.\n", encoding="utf-8")
        if output.exists() or output.is_symlink():
            raise ValueError("output appeared during preparation")
        stage.rename(output)
    print(f"Prepared offline-only source at {output}")
    print(f"SDK: {sdk}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--debugprobe", type=Path, required=True)
    parser.add_argument("--sdk", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    prepare(args.debugprobe, args.sdk, args.output)


if __name__ == "__main__":
    main()
