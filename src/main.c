#include "spoof.h"
#include "util.h"
#include <time.h>

int main(int argc, char **argv)
{
    (void)argc; (void)argv;

    /* Seed the PRNG. In a real tool, this should use a cryptographically
       secure source, but for testing identifiers rand() is sufficient. */
    srand((unsigned)time(NULL) ^ GetCurrentProcessId());

    LOG("HWID spoofer — user-mode");
    LOG("requires: admin, reboot after");

    spoof_values v;
    spoof_generate(&v);

    LOG("generated:");
    LOG("  MachineGuid   = %ls", v.machine_guid);
    LOG("  ProductId     = %ls", v.product_id);
    LOG("  HwProfileGuid = %ls", v.hw_profile_guid);
    LOG("  ComputerName  = %ls", v.computer_name);
    LOG("  InstallDate   = %lu", (unsigned long)v.install_date);
    LOG("  VolumeSerial  = %08lX", (unsigned long)v.volume_serial);

    int fails = spoof_apply(&v);
    if (fails == 0) {
        OK("done — reboot to apply");
        return 0;
    }
    ERR("%d writes failed", fails);
    return 1;
}
