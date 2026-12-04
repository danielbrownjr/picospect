# Picospectre

An experimental advanced embedded debug and diagnostic instrument for the Waveshare RP2040-GEEK.

## Status

Pre-implementation (M0). No firmware, supported target matrix, validated build or release is available yet. Do not flash or connect a target based on this repository alone.

## Goals

- P0: CMSIS-DAP v2, SWD, CDC UART, OpenOCD and probe-rs interoperability.
- P1: LCD status, connection diagnostics, passive UART capture and loss-aware microSD logging.
- P2: qualified voltage sensing, I2C diagnostics, bounded PIO logic capture and host utilities.

The implementation language and upstream foundation will be selected after feasibility investigation. Existing protocol implementations are preferred over reinvention.

See [roadmap](docs/roadmap.md), [engineering constraints](docs/engineering.md) and [contributing](CONTRIBUTING.md).

## References

- [Waveshare RP2040-GEEK](https://www.waveshare.com/wiki/RP2040-GEEK)
- [Raspberry Pi Debug Probe](https://github.com/raspberrypi/debugprobe)
- [Rusty Probe](https://github.com/probe-rs/rusty-probe-firmware)

## Licensing

Original Picospectre contributions are licensed under the [GNU Affero General Public License, version 3 or any later version (AGPL-3.0-or-later)](LICENSE). Third-party materials retain their applicable licenses and copyright notices; see [third-party provenance](docs/third-party-provenance.md). Firmware redistribution requires corresponding source and applicable notices. The license is not a grant of USB identifiers, trademark rights, or hardware qualification.
