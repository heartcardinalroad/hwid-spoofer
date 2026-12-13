
#ifndef HWID_REG_H
#define HWID_REG_H

#include <windows.h>

LSTATUS reg_write_sz(HKEY root, const wchar_t *subkey,
                     const wchar_t *name, const wchar_t *value);

LSTATUS reg_write_dword(HKEY root, const wchar_t *subkey,
                        const wchar_t *name, DWORD value);

LSTATUS reg_read_sz(HKEY root, const wchar_t *subkey,
                    const wchar_t *name, wchar_t *out, DWORD out_chars);

#endif
