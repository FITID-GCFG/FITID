@echo off
setlocal
chcp 65001 >nul
cd /d "%~dp0\..\.."
set "DESTINO=%CD%"
echo FITID - Copiar ambiente local da versao apresentada
echo Este script nao importa SQL, nao altera a pasta antiga e nao mostra senhas.
set /p "ORIGEM=Cole o caminho da pasta antiga do FITID: "
set "ORIGEM=%ORIGEM:"=%"
if not exist "%ORIGEM%\backend\package.json" (echo Pasta invalida. & pause & exit /b 1)
if not exist "%ORIGEM%\web\package.json" (echo Pasta invalida. & pause & exit /b 1)
if not exist "%ORIGEM%\mobile\package.json" (echo Pasta invalida. & pause & exit /b 1)
for %%D in ("%ORIGEM%") do set "ORIGEM=%%~fD"
if /I "%ORIGEM%"=="%DESTINO%" (echo Use a pasta ANTIGA, nao esta. & pause & exit /b 1)
for %%F in (backend\.env web\.env.local mobile\.env.development firmware\fitid_firmware_v4_gif\config.h) do (
  if exist "%ORIGEM%\%%F" (
    if not exist "%DESTINO%\%%F" (
      copy /Y "%ORIGEM%\%%F" "%DESTINO%\%%F" >nul
      if errorlevel 1 (echo Falha ao copiar %%F & pause & exit /b 1)
      echo Configuracao copiada: %%F
    ) else (echo Preservada configuracao existente: %%F)
  ) else (echo AVISO: ausente na pasta antiga: %%F)
)
echo.
choice /C SN /N /M "Reaproveitar node_modules se o package-lock for identico? [S/N] "
if errorlevel 2 goto fim
for %%D in (backend web mobile) do call :deps %%D
:fim
echo.
echo Revise os avisos. Execute VERIFICAR_FITID.bat depois.
echo Se faltarem dependencias, use PREPARAR_FITID.bat.
pause
exit /b 0
:deps
if not exist "%ORIGEM%\%1\node_modules\" (echo %1: dependencias ausentes na origem. & exit /b 0)
if exist "%DESTINO%\%1\node_modules\" (echo %1: dependencias locais preservadas. & exit /b 0)
fc /b "%ORIGEM%\%1\package-lock.json" "%DESTINO%\%1\package-lock.json" >nul
if errorlevel 1 (echo %1: lockfile diferente; use PREPARAR_FITID.bat. & exit /b 0)
robocopy "%ORIGEM%\%1\node_modules" "%DESTINO%\%1\node_modules" /E /XJ /R:1 /W:1 /NFL /NDL /NJH /NJS /NP >nul
if errorlevel 8 (echo %1: falha ao copiar dependencias; use PREPARAR_FITID.bat. & exit /b 0)
echo %1: dependencias copiadas.
exit /b 0
