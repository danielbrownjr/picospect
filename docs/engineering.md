# Engineering constraints

Retain established CMSIS-DAP implementations where feasible. Compare C, Rust and hybrid options against P0 in M0. Keep transport timing independent of display and storage, with bounded queues, explicit ownership, audited unsafe code and observable loss.

Use board-specific manufacturer documentation; distinguish documented facts from measurements. Qualify electrical compatibility, voltage reference, current limits and backfeeding before target operations. Never assume the exposed 3.3 V supply can power arbitrary targets. Passive UART receive must not drive the target RX line. Unknown target identity remains unknown; DAP ID alone is insufficient.

Pin dependencies, record exact upstream revisions, licenses and USB identifier requirements. Preserve ELF/UF2 provenance and hashes. Test parsers, queues and state transitions using synthetic tests. On authorized fixtures verify USB enumeration, reconnect, SWD clock, host interoperability, latency under LCD/SD load, storage faults, saturation and reset. Record unexecuted tests; never infer physical acceptance from compilation.

No private operational records, automatic publication or unauthorized hardware activity. Resolve licensing before importing or distributing firmware.
