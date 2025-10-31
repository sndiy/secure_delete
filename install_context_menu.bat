@echo off
echo ==========================================
echo   Instalasi Context Menu - Hapus Aman
echo ==========================================
echo.

REM Cek apakah dijalankan sebagai administrator
net session >nul 2>&1
if %errorLevel% neq 0 (
    echo Error: Script ini harus dijalankan sebagai Administrator!
    echo Klik kanan pada file ini dan pilih "Run as administrator"
    pause
    exit /b 1
)

REM Dapatkan lokasi file executable
set "EXE_PATH=%~dp0secure_delete.exe"

if not exist "%EXE_PATH%" (
    echo Error: File secure_delete.exe tidak ditemukan!
    echo Pastikan file secure_delete.exe ada di folder yang sama dengan script ini.
    pause
    exit /b 1
)

echo Installing context menu untuk file...
REM Tambahkan context menu untuk file
reg add "HKEY_CLASSES_ROOT\*\shell\SecureDelete" /ve /d "Hapus Secara Aman" /f
reg add "HKEY_CLASSES_ROOT\*\shell\SecureDelete" /v "Icon" /d "%EXE_PATH%,0" /f
reg add "HKEY_CLASSES_ROOT\*\shell\SecureDelete\command" /ve /d "\"%EXE_PATH%\" \"%%1\"" /f

echo Installing context menu untuk folder...
REM Tambahkan context menu untuk folder
reg add "HKEY_CLASSES_ROOT\Directory\shell\SecureDelete" /ve /d "Hapus Secara Aman" /f
reg add "HKEY_CLASSES_ROOT\Directory\shell\SecureDelete" /v "Icon" /d "%EXE_PATH%,0" /f
reg add "HKEY_CLASSES_ROOT\Directory\shell\SecureDelete\command" /ve /d "\"%EXE_PATH%\" \"%%1\"" /f

echo.
echo ==========================================
echo   Instalasi Berhasil!
echo ==========================================
echo.
echo Context menu "Hapus Secara Aman" telah ditambahkan.
echo Klik kanan pada file atau folder, lalu pilih "Hapus Secara Aman"
echo.
pause
