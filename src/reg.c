#include "reg.h"

LSTATUS reg_write_sz(HKEY root, const wchar_t *subkey,
                     const wchar_t *name, const wchar_t *value)
{
    HKEY key = NULL;
    LSTATUS st = RegOpenKeyExW(root, subkey, 0, KEY_SET_VALUE, &key);
    if (st != ERROR_SUCCESS) return st;

    DWORD bytes = (DWORD)((wcslen(value) + 1) * sizeof(wchar_t));
    st = RegSetValueExW(key, name, 0, REG_SZ, (const BYTE *)value, bytes);
    RegCloseKey(key);
    return st;
}

LSTATUS reg_write_dword(HKEY root, const wchar_t *subkey,
                        const wchar_t *name, DWORD value)
{
    HKEY key = NULL;
    LSTATUS st = RegOpenKeyExW(root, subkey, 0, KEY_SET_VALUE, &key);
    if (st != ERROR_SUCCESS) return st;

    st = RegSetValueExW(key, name, 0, REG_DWORD, (const BYTE *)&value, sizeof(value));
    RegCloseKey(key);
    return st;
}

LSTATUS reg_read_sz(HKEY root, const wchar_t *subkey,
                    const wchar_t *name, wchar_t *out, DWORD out_chars)
{
    HKEY key = NULL;
    LSTATUS st = RegOpenKeyExW(root, subkey, 0, KEY_QUERY_VALUE, &key);
    if (st != ERROR_SUCCESS) return st;

    DWORD bytes = out_chars * sizeof(wchar_t);
    DWORD type = 0;
    st = RegQueryValueExW(key, name, NULL, &type, (BYTE *)out, &bytes);
    RegCloseKey(key);
    if (st == ERROR_SUCCESS && type != REG_SZ) return ERROR_INVALID_DATATYPE;
    return st;
}
