#ifndef HWID_VOLUME_H
#define HWID_VOLUME_H

#include <windows.h>

/* Sets the NTFS volume serial for the given drive root (e.g. L"C:\\").
   Returns TRUE on success. Requires admin. */
BOOL set_volume_serial(wchar_t drive_letter, DWORD new_serial);

#endif
