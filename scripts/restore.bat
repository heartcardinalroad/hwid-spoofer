@echo off
setlocal
if "%~1"=="" (
    echo usage: restore.bat ^<original-volume-serial-hex^>
    echo example: restore.bat 1A2B3C4D
    echo The original serial was printed by backup.bat.
    exit /b 2
)
if not exist backup (
    echo backup\ not found. Run backup.bat before the first spoof.
    exit /b 2
)

reg import backup\machineguid.reg
reg import backup\ntver.reg
reg import backup\idconfigdb.reg
reg import backup\computername.reg

fsutil volume serial C: %~1

echo.
echo Restored. Reboot required.
endlocal
