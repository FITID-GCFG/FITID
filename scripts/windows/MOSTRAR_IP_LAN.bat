@echo off
setlocal
chcp 65001 >nul

echo =============================================
echo FITID - IPV4 PARA ESP32 / REDE LOCAL
echo =============================================
echo.
powershell -NoProfile -Command "Get-NetIPAddress -AddressFamily IPv4 ^| Where-Object { -not $_.IPAddress.StartsWith('169.254.') -and $_.IPAddress -ne '127.0.0.1' } ^| Select-Object InterfaceAlias,IPAddress ^| Format-Table -AutoSize"
echo.
echo Use o IPv4 da interface conectada a mesma rede Wi-Fi da ESP32.
echo Exemplo no config.h: http://192.168.0.25:3000
pause
