@echo off
echo ========================================
echo    IMPORT DES PHOTOS DANS LA BASE
echo ========================================
echo.

echo Vérification de Python...
python --version >nul 2>&1
if errorlevel 1 (
    echo ❌ Python n'est pas installé ou n'est pas dans le PATH
    echo Veuillez installer Python depuis https://python.org
    pause
    exit /b 1
)

echo ✅ Python détecté

echo.
echo Vérification du module mysql-connector...
python -c "import mysql.connector" >nul 2>&1
if errorlevel 1 (
    echo ❌ Module mysql-connector non trouvé
    echo Installation du module...
    pip install mysql-connector-python
    if errorlevel 1 (
        echo ❌ Échec de l'installation du module
        pause
        exit /b 1
    )
)

echo ✅ Module mysql-connector disponible

echo.
echo 🚀 Lancement de l'import des photos...
echo.

python import_photos.py

echo.
echo ========================================
echo Import terminé!
echo ========================================
pause 