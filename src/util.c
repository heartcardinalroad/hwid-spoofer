
#include "util.h"

int random_hex(char *buf, size_t n)
{
    static const char hex[] = "0123456789abcdef";
    for (size_t i = 0; i < n; i++) {
        buf[i] = hex[rand() % 16];
    }
    buf[n] = '\0';
    return 0;
}

int random_guid(char *buf, size_t buf_len)
{
    unsigned char b[16];
    for (int i = 0; i < 16; i++) b[i] = (unsigned char)(rand() & 0xFF);
    /* RFC 4122 version 4 */
    b[6] = (unsigned char)((b[6] & 0x0F) | 0x40);
    b[8] = (unsigned char)((b[8] & 0x3F) | 0x80);

    int written = snprintf(buf, buf_len,
        "{%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x}",
        b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7],
        b[8], b[9], b[10], b[11], b[12], b[13], b[14], b[15]);
    return (written > 0 && (size_t)written < buf_len) ? 0 : -1;
}

DWORD random_volume_serial(void)
{
    DWORD s = ((DWORD)rand() << 16) ^ (DWORD)rand();
    return s == 0 ? 0x12345678u : s;
}
