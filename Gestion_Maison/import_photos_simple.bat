@echo off
echo ========================================
echo    IMPORT DES PHOTOS DANS LA BASE
echo ========================================
echo.

echo Lancement du script PowerShell...
echo.

powershell -ExecutionPolicy Bypass -File "import_photos.ps1"

echo.
echo ========================================
echo Import terminé!
echo ========================================
pause 