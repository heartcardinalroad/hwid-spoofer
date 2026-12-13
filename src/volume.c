#include "volume.h"
#include <winioctl.h>
#include <stdio.h>

BOOL set_volume_serial(wchar_t drive_letter, DWORD new_serial)
{
    wchar_t path[8];
    swprintf(path, 8, L"\\\\.\\%c:", drive_letter);

    HANDLE h = CreateFileW(path, GENERIC_READ | GENERIC_WRITE,
                           FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                           OPEN_EXISTING, 0, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        return FALSE;
    }

    /* IOCTL_VOLUME_SET_VOLUME_SERIAL is undocumented but stable across Win7-11.
       Defined manually as it is not in public headers. */
    const DWORD IOCTL_VOLUME_SET_VOLUME_SERIAL = 0x0009C048;
    DWORD in[1] = { new_serial };
    DWORD bytes = 0;
    BOOL ok = DeviceIoControl(h, IOCTL_VOLUME_SET_VOLUME_SERIAL,
                              in, sizeof(in), NULL, 0, &bytes, NULL);

    CloseHandle(h);
    return ok;
}
