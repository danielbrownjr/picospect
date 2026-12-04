# Third-party provenance (pre-implementation inventory)

M1A consumes pinned public upstream source at local preparation/build time,
not a copied upstream source tree committed to this repository.

| Component | Upstream license baseline |
| --- | --- |
| Raspberry Pi Debug Probe | MIT except where individually specified |
| CMSIS-DAP within Debug Probe | Apache-2.0 headers in inspected DAP files |
| Pico SDK | BSD-3-Clause at top level |
| TinyUSB | MIT at top level |
| FreeRTOS Kernel | MIT at top level |
| picotool | Review exact pinned license and components before redistribution |

Exact revisions and URLs: [dependency manifest](../firmware/dependencies.json).
The preparation script archives committed upstream source (including license
files and original notices) and modifies selected files in disposable output.
Record the modifications and preserve all applicable copyright, license and
NOTICE obligations in any later distribution. The manifest is not a complete
transitive bill of materials or a license compatibility determination.
No product license is granted by this inventory. Product licensing and
USB VID/PID authority remain separate decisions.
