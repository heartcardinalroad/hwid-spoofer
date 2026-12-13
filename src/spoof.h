#ifndef HWID_SPOOF_H
#define HWID_SPOOF_H

#include <windows.h>

typedef struct {
    wchar_t machine_guid[64];
    wchar_t product_id[64];
    wchar_t hw_profile_guid[64];
    wchar_t computer_name[64];
    DWORD   install_date;
    DWORD   volume_serial;
} spoof_values;

void spoof_generate(spoof_values *v);
int spoof_apply(const spoof_values *v);

#endif
