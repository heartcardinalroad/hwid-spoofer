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
