@echo off
setlocal
if not exist backup mkdir backup

reg export "HKLM\SOFTWARE\Microsoft\Cryptography" backup\machineguid.reg /y
reg export "HKLM\SOFTWARE\Microsoft\Windows NT\CurrentVersion" backup\ntver.reg /y
reg export "HKLM\SYSTEM\CurrentControlSet\Control\IDConfigDB" backup\idconfigdb.reg /y
reg export "HKLM\SYSTEM\CurrentControlSet\Control\ComputerName" backup\computername.reg /y

echo Original volume serial:
vol C:

echo.
echo Backup written to backup\*.reg
echo Record the volume serial above; restore.bat needs it as an argument.
endlocal
