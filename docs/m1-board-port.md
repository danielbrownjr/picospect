# M1A: pinned GEEK board and offline build port

Status: source candidate for independent review and offline target compilation.
Not runtime firmware; not authorized for flashing.

## Foundation

Use the pinned Debug Probe C reference selected by M0. See
[dependency manifest](../firmware/dependencies.json) for exact commits.
No upstream source or dependency checkout is mutated: the preparation tool
archives committed source into a new directory and applies exact-match edits.
It fails closed on wrong revisions, dirty dependencies, existing outputs or
unexpected source anchors. Original upstream notices remain in the generated
tree; do not distribute that tree or its binaries before the full license
inventory and product license are resolved. See
[third-party provenance](third-party-provenance.md).

The dedicated SDK board describes the RP2040 (not RP2350), 12 MHz crystal and
4 MiB flash. SWD uses GP2/3, UART1 GP4/5, SPI0 SD GP18/19/20/23, I2C0 GP28/29.
No default activity LED or SMPS pin. LCD GP8–12 and GP25 are reserved; no
target reset or voltage-reference pin is assigned. No target supply claim.

## Offline preparation and validation

Requires existing Python 3.12+, Git, CMake, Ninja, and the M0 ARM toolchain.
Use clean, already-present checkouts at the exact manifest revisions including
the initialized FreeRTOS and TinyUSB submodules. The tool does not clone,
install, flash, start a USB stack, or communicate with devices.

From the repository root:

```sh
python3 -m unittest discover -s firmware/tests -p 'test_*.py'
sh firmware/tools/test_host.sh
python3 firmware/tools/prepare.py --debugprobe /absolute/pinned/debugprobe \
  --sdk /absolute/pinned/pico-sdk --output build/m1a-source
cmake -S build/m1a-source -B build/m1a-target -G Ninja \
  -DPICO_BOARD=picospectre_geek -DPICO_PLATFORM=rp2040 \
  -DPICO_SDK_PATH=/absolute/pinned/pico-sdk \
  -DPICO_NO_PICOTOOL=1 -DPICO_SDK_FETCH_FROM_GIT=OFF \
  -DFETCHCONTENT_FULLY_DISCONNECTED=ON
cmake --build build/m1a-target --parallel 2
```

Use a fresh output directory for each preparation. Verify dependency gitlinks
and any build-relevant nested SDK components against their parent commits.
Record compiler versions, ELF/BIN/map, warnings and hashes. If UF2 packaging
is needed for structural inspection only, use the pinned host picotool with
USB disabled, as in M0. Never flash any output of this slice.

## Deliberate limitations / merge and hardware gates

- Offline-only build: device IDs are invalid zero sentinels, not a VID/PID
  allocation. The entry point parks before upstream hardware/USB setup.
  Volatile read retains the downstream source for compile/link inspection;
  verify linked symbols rather than assuming retained size. Do not treat
  the offline park as physical safe-state qualification.
- No actual USB enumeration, DAP command execution or CDC UART bridge is
  enabled in this slice. The UART bridge now has DTR-gated ownership and bounded service on
  the USB task; runtime qualification remains pending.
- The SWJ clock handler uses unsigned Hz directly and validates the divider.
  Accepted requests persist across disconnect and reconnect; invalid requests
  leave the prior clock unchanged. The PIO divider is updated after draining
  pending commands. A nominal effective-Hz accessor is provided for later
  diagnostics. Fixed system clock is required. PIO operations now use synchronous completion via reserved PIO0 IRQ flag 0,
  with a provisional one-second command ceiling and owner-only fault teardown.
  Explicit reconnect can recover after a fault. Cross-core USB cancellation,
  packet-wide deadlines, and electrical behavior remain unqualified.
- Audit/fix USB reset, suspend/unmount, task lifetime (upstream Heap1 versus
  deletion), endpoint ownership and buffered commands before enabling
  transport. Upstream PIO FIFO waits and session cancellation need bounded
  handling. Test unsupported reset/pin commands and malformed packets.
- No LCD, SD, autobaud, logic capture or voltage measurement activation.
- A subsequent reviewed runtime slice must remove the offline park only
  after approved USB identity, source-level lifecycle fixes and tests.
  Electrical fixture and physical operation need separate owner approval.

M1 remains open. This slice establishes a compile-only board port, not
completion of P0 or authorization to operate the instrument.

## M1B step 2 checks

Run `cc -std=c11 -Wall -Wextra -Werror firmware/tests/test_pio_wait.c -o /tmp/picospectre-pio-wait-test` and execute the resulting host test. Target compile and review must verify PIO IRQ flag ownership, completion semantics, FIFO timeout, pad release and fault propagation. The one-second bound is per command, not a bound on a complete CMSIS-DAP packet. USB reset/unmount cancellation must be marshalled to the DAP owner in step 5; never call the owner-only teardown concurrently. Offline guard remains mandatory.

## M1B step 3: USB packet boundary

One outstanding CMSIS-DAP transaction replaces the upstream shared rings. USB task owns endpoint submissions; DAP worker uses private request/response copies. Validate received length and worst-case reply before dispatch, reject unsupported compound/atomic commands, match/timestamp flags, JTAG/SWO/vendor extensions and active SWJ pin writes. Advertise one packet. Failed or unexpected transfers latch an endpoint fault until reset. Generation fencing discards old responses, not old target-side effects. Worker deletion, reset/suspend cancellation, watchdog concurrency and packet-wide timing remain blocking step-5 work. No claim of interoperability until native and physical qualification. Run host test with `cc -std=c11 -Wall -Wextra -Werror firmware/tests/test_dap_packet.c -o /tmp/picospectre-dap-packet-test` and execute it.

## M1B step 4: UART session ownership

UART1 GP4/5 are inputs with pulls disabled outside a valid mounted, nonsuspended, DTR-asserted CDC session. The USB owner handles all CDC and UART operations; the old UART task is inert until step 5 removes it. Close releases pins before peripheral reset, discards pending session data rather than draining indefinitely, and clears DTR on suspend, unmount and mount. Resume requires a fresh DTR assertion. Valid framing is 5–8 data bits, one or two stop bits, none/odd/even parity; the provisional baud range is 1200–115200 with the autobaud sentinel excluded. Break is deliberately unsupported. At most 32 bytes in each direction per service pass; TX backpressure leaves host data buffered, RX losses/errors are counted locally with saturating counters (not yet exposed to host). The counters do not measure every lost hardware byte. Active format changes may discard queued data. TinyUSB in-flight packet retirement and watchdog concurrency remain step-5 gates; no claim of zero stale bytes or measured latency. Run `cc -std=c11 -Wall -Wextra -Werror firmware/tests/test_uart_policy.c -o /tmp/picospectre-uart-test` and execute. Native build and physical tests are pending.

## M1B step 5: persistent lifecycle

Two persistent workers allocated once before scheduler startup; USB owner runs nonblocking TinyUSB service and CDC, DAP owner alone touches PIO. No mount-driven task allocation, deletion, suspend or resume. Class reset advances generation and retires endpoint buffers; worker acknowledges only after owner teardown and DAP state reset. Suspend/unmount or endpoint fault fences DAP until USB bus reset; no automatic target re-drive. Cooperative cancellation checks at PIO operation/wait boundaries and a provisional two-second packet budget prevent further PIO operations after cancellation is observed. This is not a hard real-time bound on CMSIS-DAP CPU processing or fault hooks; measure reset ordering, in-flight transfer retirement, timing, fault/reset behavior and stack/heap usage before enabling runtime. Single packet count and capability bits now reflect the restricted protocol. Run host test `cc -std=c11 -Wall -Wextra -Werror firmware/tests/test_session_policy.c -o /tmp/picospectre-session-test` and execute it. Offline park and invalid USB IDs remain mandatory. No hardware or target build qualification is claimed.

## Independent review remediation (F-01/F-02/F-03/F-04/F-07/I-09)

SDK default UART macros are intentionally absent; the explicit bridge profile still owns UART1 GP4/5. Both SDK stdio UART and USB backends are disabled for the target. Generated source checks enforce these choices and the offline guard. Native qualification must inspect the ELF/map for absence of stdio UART initialization/output and confirm the strong `tud_umount_cb` definition. Physical qualification must measure GP4 high impedance before DTR; no physical claim is made. Above-maximum SWD requests use divider 1; zero and unrepresentably slow requests fail without changing the prior setting. `sh firmware/tools/test_host.sh` compiles and executes every C policy test with strict warnings and runs the Python suite. The CDC ACM descriptor advertises line coding and serial state (0x02). Suspend intentionally fences DAP until a USB bus reset. Use unplug/replug or a host port reset followed by a fresh debug session. Deconfiguration/reconfiguration alone leaves DAP fenced. UART requires fresh DTR. Verify host sleep/resume and recovery before runtime acceptance. Fatal fault safe-state (F-05), integration harness (F-06), TransferAbort and unsupported pin/reset behavior (F-08), host interoperability and USB identity remain gates before lifting the offline park. No hosted CI required for this slice.

## F-05 fatal fault containment candidate

After the offline guard, arm the RP2040 watchdog for 3000 ms without debug pause. USB owner feeds only when the DAP worker heartbeat is younger than 2500 ms. A stalled DAP worker can therefore allow up to approximately 5500 ms from last heartbeat to reset, plus reset/boot latency; this is not a measured electrical bound. Fatal allocation/stack hooks, task startup failure and USB initialization failure disable target pad outputs and pulls directly and request a full watchdog reset without locks, logging or RTOS calls. The peer core may still be in a GPIO write before reset; the direct pad writes alone are not guaranteed permanent containment. A watchdog-enable-caused reboot parks before peripheral setup and needs a deliberate power cycle/reset for recovery. This does not prove containment of arbitrary CPU faults, corrupt hardware, clock loss or reset circuitry failure. Native disassembly must verify reset selection, hook linkage, watchdog feed/start order and boot latch; physical fault injection/high-Z testing requires separate authorization and disconnected target fixture. Offline guard and invalid USB identifiers unchanged. F-06 and F-08 remain gates.

## F-06/F-08 transport integration and protocol candidate

The host runner now compiles the actual endpoint overlay with narrowly scoped TinyUSB, DAP and critical-section stubs. It exercises the worker step used by the production loop, normal round trips, backpressure, invalid packets, no-reply abort, unsupported reset, reset during dispatch, cooperative timeout, deconfigure/reconfigure fencing, suspend with outstanding OUT, failed transfers/submissions and short IN completion. This is deterministic interleaving coverage, not real multicore or DCD execution. TransferAbort is consumed without an IN response; the single-outstanding design cannot receive an asynchronous abort during an active request. Cancellation remains cooperative through session generation/deadline. SWJ pin queries are immediate/read-only (select and wait zero), actual SWCLK/SWDIO input samples, absent nRESET represented logically deasserted (not a measured signal); no physical reset or pin writes supported. ResetTarget returns DAP_ERROR and zero executed. A narrow SWD transfer cursor fix recomputes consumed bytes from the prevalidated original request after early errors, not a partially advanced pointer. Generated upstream execution under fault injection and real host compatibility remain qualification gates. Offline guard and invalid USB identifiers unchanged.

## USB reset and fatal fault entry

The generated GEEK target rejects the USB vendor reset-to-application request and retains the USB-requested ROM BOOTSEL path. Verify both requests with a real host only at the later authorized fixture gate.

The RP2040 HardFault vector and SDK panic dispatch enter the common fatal reset path through an assembly entry. It selects an aligned 256-byte emergency stack for the current core before using either stack pointer. The path requires the handler to be reachable and executable. Exception entry can lock up before the handler runs if stacking fails, and a nested fault or inaccessible bus can prevent reset handling. The already-armed watchdog remains the fallback when hardware permits.
