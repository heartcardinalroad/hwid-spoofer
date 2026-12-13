#include "spoof.h"
#include "reg.h"
#include "volume.h"
#include "util.h"

void spoof_generate(spoof_values *v)
{
    memset(v, 0, sizeof(*v));

    random_guid(v->machine_guid, 64);
    random_guid(v->hw_profile_guid, 64);

    /* ProductId format: XXXXX-XXXXX-XXXXX-XXXXX (20 hex chars, dashes). */
    char pid[32];
    random_hex(pid, 20);
    swprintf(v->product_id, 64,
             L"%.5hs-%.5hs-%.5hs-%.5hs",
             pid, pid + 5, pid + 10, pid + 15);

    /* Computer name: 15 chars, alnum uppercase, leading letter. */
    char name[16];
    random_hex(name, 15);
    for (int i = 0; i < 15; i++) {
        name[i] = (char)((name[i] >= 'a') ? (name[i] - 'a' + 'A') : name[i]);
    }
    name[0] = 'D';
    mbstowcs(v->computer_name, name, 64);

    /* Install date: random epoch between 2018-01-01 and 2024-01-01. */
    v->install_date = 1514764800u + (DWORD)(rand() % 189345600);

    v->volume_serial = random_volume_serial();
}

static int apply_sz(const wchar_t *subkey, const wchar_t *name, const wchar_t *val)
{
    LSTATUS st = reg_write_sz(HKEY_LOCAL_MACHINE, subkey, name, val);
    if (st != ERROR_SUCCESS) {
        ERR("reg write %ls\\%ls failed: %lu", subkey, name, (unsigned long)st);
        return 1;
    }
    OK("%ls\\%ls = %ls", subkey, name, val);
    return 0;
}

static int apply_dword(const wchar_t *subkey, const wchar_t *name, DWORD val)
{
    LSTATUS st = reg_write_dword(HKEY_LOCAL_MACHINE, subkey, name, val);
    if (st != ERROR_SUCCESS) {
        ERR("reg write %ls\\%ls failed: %lu", subkey, name, (unsigned long)st);
        return 1;
    }
    OK("%ls\\%ls = %lu", subkey, name, (unsigned long)val);
    return 0;
}

int spoof_apply(const spoof_values *v)
{
    int fails = 0;

    fails += apply_sz(L"SOFTWARE\\Microsoft\\Cryptography",
                      L"MachineGuid", v->machine_guid);

    fails += apply_sz(L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",
                      L"ProductId", v->product_id);

    fails += apply_dword(L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",
                         L"InstallDate", v->install_date);

    fails += apply_sz(L"SYSTEM\\CurrentControlSet\\Control\\IDConfigDB\\Hardware Profiles\\0001",
                      L"HwProfileGuid", v->hw_profile_guid);

    fails += apply_sz(L"SYSTEM\\CurrentControlSet\\Control\\ComputerName\\ComputerName",
                      L"ComputerName", v->computer_name);

    fails += apply_sz(L"SYSTEM\\CurrentControlSet\\Control\\ComputerName\\ActiveComputerName",
                      L"ComputerName", v->computer_name);

    if (!set_volume_serial(L'C', v->volume_serial)) {
        ERR("volume serial write failed (needs admin / NTFS)");
        fails++;
    } else {
        OK("C: volume serial = %08lX", (unsigned long)v->volume_serial);
    }

    return fails;
}
