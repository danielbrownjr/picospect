#ifndef PICOSPECTRE_DAP_PACKET_POLICY_H
#define PICOSPECTRE_DAP_PACKET_POLICY_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define PS_PACKET_SIZE 64u
/* TransferAbort is a no-reply command. With one outstanding transaction
 * it is consumed between transactions, not an out-of-band interrupt. */
static inline bool ps_dap_no_reply(const uint8_t *p, size_t n) {
    return p && n && n <= PS_PACKET_SIZE && p[0] == 0x07u;
}
/* Conservative M1 command subset. No compound commands, SWO, JTAG,
 * match, timestamp, arbitrary pin manipulation or vendor extensions.
 * Validate actual USB length and worst-case response before dispatch.
 * Trailing padding is allowed for hosts sending fixed-size packets. */
static inline bool ps_dap_packet_valid(const uint8_t *p, size_t n) {
    if (!p || !n || n > PS_PACKET_SIZE) return false;
    size_t pos = 0, out = 0, count = 0;
    switch (p[0]) {
    case 0x00: return n >= 2; /* Info */
    case 0x01: return n >= 3;
    case 0x02: return n >= 2 && p[1] <= 1;
    case 0x03: return true;
    case 0x04: return n >= 6;
    case 0x05:
        if (n < 3 || p[1] != 0 || !p[2]) return false;
        count = p[2]; pos = 3; out = 3;
        while (count--) {
            if (pos >= n) return false;
            uint8_t flags = p[pos++];
            if (flags & 0xf0u) return false;
            if (flags & 2u) out += 4;
            else pos += 4;
            if (pos > n || out > PS_PACKET_SIZE) return false;
        }
        return true;
    case 0x06:
        if (n < 5 || p[1] != 0 || (p[4] & 0xf0u)) return false;
        count = (size_t)p[2] | ((size_t)p[3] << 8);
        return count && ((p[4] & 2u)
            ? count <= (PS_PACKET_SIZE - 4u) / 4u
            : count <= (n - 5u) / 4u);
    case 0x08: return n >= 6 && p[1] == 0;
    case 0x09: return n >= 3;
    case 0x0a: return true; /* explicit unsupported-reset response */
    case 0x10: return n >= 7 && p[2] == 0 &&
        !(p[3] | p[4] | p[5] | p[6]); /* immediate read-only query */
    case 0x11: return n >= 5;
    case 0x12: return n >= 2 && n >= 2u + ((p[1] ? p[1] : 256u) + 7u)/8u;
    case 0x13: return n >= 2 && !(p[1] & 0xf8u);
    case 0x1d:
        if (n < 2 || !p[1]) return false;
        count = p[1]; pos = 2; out = 2;
        while (count--) {
            if (pos >= n) return false;
            uint8_t info = p[pos++];
            if (info & 0x40u) return false;
            size_t bits = info & 0x3fu;
            size_t bytes = ((bits ? bits : 64u) + 7u)/8u;
            if (info & 0x80u) out += bytes;
            else pos += bytes;
            if (pos > n || out > PS_PACKET_SIZE) return false;
        }
        return true;
    default: return false;
    }
}
#endif
