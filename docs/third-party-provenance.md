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
| picotool | BSD-3-Clause at top level; host tooling, review bundled components before redistribution |

Exact revisions and URLs: [dependency manifest](../firmware/dependencies.json).
The preparation script archives committed upstream source (including license
files and original notices) and modifies selected files in disposable output.
Record the modifications and preserve all applicable copyright, license and
NOTICE obligations in any later distribution. The manifest is not a complete
transitive bill of materials or a license compatibility determination.
Original Picospectre contributions are AGPL-3.0-or-later under the root LICENSE.
The identified MIT, BSD-3-Clause and Apache-2.0 baselines are generally
compatible with AGPLv3; individual file terms and transitive components still
require verification. Upstream copyright and license notices remain applicable.
USB VID/PID authority is a separate decision.

## Distribution obligations

Before conveying a firmware binary, identify its exact source revision and
configuration and provide Corresponding Source through an applicable AGPLv3
section 6 method, including the modified upstream source, required interface
and build/install scripts, pinned dependencies as applicable, and applicable
license texts and notices. Preserve modification notices and dates as required.
Do not rely on a mutable repository link alone to identify the corresponding
source. Provide Installation Information when section 6 requires it for a
User Product. If a modified version supports remote interaction over a
network, comply with section 13's source-offer requirement. These obligations
do not grant USB identity or third-party trademark rights. A full generated
source and linked-component inventory, including exceptions, NOTICE files and
redistributed host tooling, remains a release gate.
