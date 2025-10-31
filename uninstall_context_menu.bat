@echo off
echo ==========================================
echo  Uninstall Context Menu - Hapus Aman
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

echo Removing context menu untuk file...
reg delete "HKEY_CLASSES_ROOT\*\shell\SecureDelete" /f 2>nul

echo Removing context menu untuk folder...
reg delete "HKEY_CLASSES_ROOT\Directory\shell\SecureDelete" /f 2>nul

echo.
echo ==========================================
echo   Uninstall Berhasil!
echo ==========================================
echo.
echo Context menu "Hapus Secara Aman" telah dihapus.
echo.
pause
