# HWID Spoofer

Open-source hardware identifier manager for Windows 10 and 11 (x64).

This is a user-mode tool designed for software testing, driver compatibility
checks, and privacy sandboxing. It regenerates registry-based identifiers and
the NTFS volume serial of the system drive.

**Source is provided. Build it yourself locally. There are no prebuilt binaries
in releases.**

---

## What this is

A C11 program that modifies user-mode-accessible Windows hardware identifiers.
On each run it generates fresh random values, applies them, and requires a
reboot to take effect. It includes a backup mechanism so original values can be
restored.

**Covered identifiers:**
- `MachineGuid` (Registry)
- `ProductId` (Registry)
- `InstallDate` (Registry)
- `HwProfileGuid` (Registry)
- `ComputerName` (Registry)
- NTFS Volume Serial for `C:` (via IOCTL)

## What this is not

- **Not a kernel-mode spoofer.** SMBIOS UUID, disk ATA serials, and CPUID
  leaves are read through firmware or ring-0 interfaces. This repository does
  not contain a kernel driver and will not accept one.
- **Not an anti-cheat bypass.** Kernel-level anti-cheat systems read
  identifiers below user-mode reach. Nothing here interacts with them.
- **Not a prebuilt distribution.** There are no `.rar` or `.exe` files in
  Releases. You build it from source.

## Identifiers covered

| Identifier | Source | Changed from user-mode |
|---|---|---|
| `MachineGuid` | `HKLM\SOFTWARE\Microsoft\Cryptography` | yes |
| `ProductId` | `HKLM\SOFTWARE\Microsoft\Windows NT\CurrentVersion` | yes |
| `InstallDate` | same | yes |
| `HwProfileGuid` | `HKLM\SYSTEM\CurrentControlSet\Control\IDConfigDB\Hardware Profiles\0001` | yes |
| `ComputerName` | `HKLM\SYSTEM\CurrentControlSet\Control\ComputerName\ComputerName` | yes |
| NTFS volume serial (C:) | `IOCTL_VOLUME_SET_VOLUME_SERIAL` on `\\.\C:` | yes |
| SMBIOS UUID | firmware | **no** |
| Disk ATA serial | drive firmware | **no** |
| MAC address | NIC | **no** |
| GPU DeviceID | PCI config space | **no** |
| CPUID leaves | CPU | **no** |

## Build

### Requirements

- Windows 10/11 x64
- CMake 3.20+
- MSVC 2019/2022 or MinGW-w64 (`x86_64-w64-mingw32-gcc`)

### MSVC

```bat
cmake -B build -A x64
cmake --build build --config Release

MinGW-w64

cmake -B build -G "MinGW Makefiles" ^
      -DCMAKE_C_COMPILER=x86_64-w64-mingw32-gcc
cmake --build build

Output: build\Release\hwid_spoofer.exe (MSVC) or build\hwid_spoofer.exe (MinGW).
Run

Run from an elevated command prompt.

hwid_spoofer.exe

The tool will generate new values, write them to the registry and volume, and
log the results. Reboot required for changes to apply across services.
Backup and restore

The tool does not automatically backup the NTFS volume serial (since it cannot
be exported to a .reg file). Use the provided scripts in the scripts/
folder.

Before the first run:

scripts\backup.bat

This exports the affected registry branches to backup\*.reg and prints the
original volume serial. Record that serial.

To restore:

scripts\restore.bat <original-volume-serial-hex>

Example: scripts\restore.bat 1A2B3C4D
Verify

After running and rebooting, check the values:

reg query "HKLM\SOFTWARE\Microsoft\Cryptography" /v MachineGuid
reg query "HKLM\SOFTWARE\Microsoft\Windows NT\CurrentVersion" /v ProductId
reg query "HKLM\SOFTWARE\Microsoft\Windows NT\CurrentVersion" /v InstallDate
reg query "HKLM\SYSTEM\CurrentControlSet\Control\IDConfigDB\Hardware Profiles\0001" /v HwProfileGuid
reg query "HKLM\SYSTEM\CurrentControlSet\Control\ComputerName\ComputerName" /v ComputerName
vol C:

wmic csproduct get uuid will not change — that value is hardcoded in the
motherboard firmware (SMBIOS), not in the registry. See Limitations.
Limitations

User-mode cannot modify identifiers that are read directly from hardware or
firmware. If an application reads these, this tool will not change what it sees:

    SMBIOS vendor, model, UUID

    Disk ATA serial and model

    MAC address (hardware burned)

    GPU DeviceID and SubsystemID

    CPUID leaves

License

MIT — see LICENSE.
