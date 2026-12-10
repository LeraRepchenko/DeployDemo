@echo off
setlocal

rem Подхватываем пути окружения, если запущены из корня проекта.
if exist env.bat call env.bat

set "BUILD_DIR=build\release"
set "DIST_DIR=dist\windows"

if not exist "%BUILD_DIR%\DeployDemo.exe" (
    echo Сначала соберите проект:
    echo   cmake -S . -B %BUILD_DIR% -G Ninja -DCMAKE_BUILD_TYPE=Release
    echo   cmake --build %BUILD_DIR%
    endlocal
    exit /b 1
)

rem Каталог распространения очищается перед каждым запуском:
rem смешение старых и новых библиотек даёт странные отказы.
if exist "%DIST_DIR%" rmdir /s /q "%DIST_DIR%"
mkdir "%DIST_DIR%"

copy /y "%BUILD_DIR%\DeployDemo.exe" "%DIST_DIR%\" >nul || goto :error

rem Инструмент должен получить сам исполняемый файл: без него windeployqt
rem не знает, какие модули Qt копировать. Ключ --compiler-runtime добавляет
rem библиотеки времени исполнения MinGW, без которых программа не стартует
rem на чистой системе.
windeployqt --release --compiler-runtime --dir "%DIST_DIR%" "%DIST_DIR%\DeployDemo.exe" || goto :error

rem Автоматическая проверка дистрибутива: отчёт пишется в файл,
rem код возврата 0 означает, что все строки отчёта в норме.
start "" /wait "%DIST_DIR%\DeployDemo.exe" --self-check "%DIST_DIR%\selfcheck.txt"
if errorlevel 1 goto :error

echo Дистрибутив готов: %DIST_DIR%
echo Отчёт самопроверки: %DIST_DIR%\selfcheck.txt
endlocal
exit /b 0

:error
echo Развёртывание не выполнено
endlocal
exit /b 1
