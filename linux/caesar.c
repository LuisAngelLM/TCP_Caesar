#include "caesar.h"
#include <ctype.h>

static char rot_alpha(char c, int shift) {
    if ('a' <= c && c <= 'z') {
        int base = 'a';
        return (char)((((c - base) + shift) % 26) + base);
    }
    if ('A' <= c && c <= 'Z') {
        int base = 'A';
        return (char)((((c - base) + shift) % 26) + base);
    }
    return c;
}

static char rot_digit(char c, int shift) {
    if ('0' <= c && c <= '9') {
        int base = '0';
        return (char)((((c - base) + (shift % 10)) % 10) + base);
    }
    return c;
}

size_t caesar_encrypt_bytes(const char* plaintext, uint8_t shift,
                            uint8_t* out, size_t out_cap) {
    if (!out || out_cap == 0) return 0;
    size_t w = 0;
    out[w++] = (uint8_t)(shift % 26);
    for (const char* p = plaintext; *p; ++p) {
        char c = *p;
        if (isalpha((unsigned char)c)) {
            c = rot_alpha(c, shift % 26);
        } else if (isdigit((unsigned char)c)) {
            c = rot_digit(c, shift);
        }
        if (w < out_cap) {
            out[w++] = (uint8_t)c;
        } else {
            break;
        }
    }
    return w;
}

size_t caesar_decrypt_bytes(const uint8_t* in, size_t in_len,
                            char* out, size_t out_cap) {
    if (!in || in_len == 0 || !out || out_cap == 0) return 0;
    uint8_t shift = in[0] % 26;
    int inv = (26 - shift) % 26;
    int inv_d = (10 - (shift % 10)) % 10;
    size_t w = 0;
    for (size_t i = 1; i < in_len; ++i) {
        char c = (char)in[i];
        if (isalpha((unsigned char)c)) {
            c = rot_alpha(c, inv);
        } else if (isdigit((unsigned char)c)) {
            c = rot_digit(c, inv_d);
        }
        if (w + 1 < out_cap) {
            out[w++] = c;
        } else {
            break;
        }
    }
    if (w < out_cap) {
        out[w] = '\0';
    }
    return w;
}