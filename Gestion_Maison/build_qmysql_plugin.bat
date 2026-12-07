@echo off
setlocal

REM === Chemins à adapter si besoin ===
set QT_PATH=C:\Qt\5.15.17\mingw81_64
set MYSQL_PATH=C:\Users\Hp\Music\mysql-connector-c-6.1.11-winx64

REM === Chemins internes ===
set QMAKE=%QT_PATH%\bin\qmake.exe
set MINGW_MAKE=%QT_PATH%\..\Tools\mingw810_64\bin\mingw32-make.exe
if not exist "%MINGW_MAKE%" set MINGW_MAKE=%QT_PATH%\bin\mingw32-make.exe
set PLUGIN_SRC=%QT_PATH%\src\plugins\sqldrivers
set BUILD_DIR=%CD%\build_qmysql

REM === Création du dossier de build ===
if exist "%BUILD_DIR%" rmdir /s /q "%BUILD_DIR%"
mkdir "%BUILD_DIR%"
cd /d "%BUILD_DIR%"

REM === Copier les sources du plugin ===
xcopy /E /I /Y "%PLUGIN_SRC%" .
cd mysql

REM === Générer le Makefile ===
"%QMAKE%" "INCLUDEPATH+=%MYSQL_PATH%\include" "LIBS+=-L%MYSQL_PATH%\lib -llibmysql" mysql.pro
if errorlevel 1 goto :error

REM === Compiler le plugin ===
"%MINGW_MAKE%"
if errorlevel 1 goto :error

REM === Copier le plugin compilé ===
set DEST=%QT_PATH%\plugins\sqldrivers
copy /Y "release\qsqlmysql.dll" "%DEST%\qsqlmysql.dll"
if exist "release\qsqlmysql.dll.debug" copy /Y "release\qsqlmysql.dll.debug" "%DEST%\qsqlmysql.dll.debug"

cd /d "%CD%"
echo.
echo ========================================
echo   Plugin QMYSQL compilé et installé !
echo ========================================
pause
exit /b 0

:error
echo.
echo ========================================
echo   ERREUR lors de la compilation du plugin
echo ========================================
pause
exit /b 1 