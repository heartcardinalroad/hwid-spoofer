
#ifndef HWID_UTIL_H
#define HWID_UTIL_H

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LOG(fmt, ...)  fprintf(stdout, "[*] " fmt "\n", ##__VA_ARGS__)
#define OK(fmt, ...)   fprintf(stdout, "[+] " fmt "\n", ##__VA_ARGS__)
#define ERR(fmt, ...)  fprintf(stderr, "[-] " fmt "\n", ##__VA_ARGS__)

/* Fills buf with a random lowercase hex string of n chars + NUL. Returns 0 on success. */
int random_hex(char *buf, size_t n);

/* Fills buf with a random GUID string {xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx}. */
int random_guid(char *buf, size_t buf_len);

/* Generates a random 32-bit volume serial (nonzero). */
DWORD random_volume_serial(void);

#endif
