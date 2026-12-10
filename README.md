# DeployDemo

Лабораторная работа №16. Сборка проекта в CMake + deploy (`windeployqt`, `linuxdeployqt`).

## Цель работы

Освоить современную систему сборки CMake для Qt-проектов: переписать `.pro`-файл на `CMakeLists.txt`, подключать модули Qt, настраивать цели и зависимости, а также подготовить дистрибутив приложения для Windows и Linux. Понять разницу между статической и динамической линковкой и почему готовое приложение должно работать на машине без установленного Qt.

## Постановка задачи

Реализовать приложение **DeployDemo**:

1. Перевести проект на CMake (`cmake_minimum_required`, `project`, `qt_add_executable`).
2. Подключить модули `Core`, `Gui`, `Widgets`, `Sql`, `Network`, `Svg`.
3. Встроить ресурсы (`resources.qrc` / `qt_add_resources`) и форму `aboutdialog.ui`.
4. Реализовать самопроверку окружения: версия Qt, путь плагинов, доступность SQLite, SSL, ресурсов, шрифтов.
5. Добавить режим `--self-check [файл]` для проверки дистрибутива без ручного запуска.
6. Подготовить скрипты `windeployqt` (Windows) и `linuxdeployqt` (Linux).
7. Собрать Release и проверить, что приложение запускается без установленного Qt.
8. Описать отличия статической и динамической линковки.

## Теоретическое обоснование

### 1. Три стадии сборки

CMake выполняет настройку (описание целей → правила), генерацию (файлы для сборщика) и управляет сборкой. В отличие от qmake, CMake — полноценный язык сценариев: цели, свойства, области видимости, поиск пакетов, тесты, установка и упаковка.

### 2. Цели и области видимости

Цель — исполняемый файл или библиотека. `target_link_libraries` имеет область видимости: `PRIVATE` нужна только этой цели, `INTERFACE` — только потребителям, `PUBLIC` — и той и другим. У исполняемого файла потребителей нет, поэтому используется `PRIVATE`.

### 3. Qt-команды CMake

```cmake
find_package(Qt6 6.3 REQUIRED COMPONENTS Core Gui Widgets Sql Network Svg)
qt_standard_project_setup()
qt_add_executable(DeployDemo main.cpp mainwindow.cpp mainwindow.h)
target_link_libraries(DeployDemo PRIVATE Qt6::Widgets Qt6::Sql Qt6::Network)
```

`qt_standard_project_setup()` включает AUTOMOC/AUTOUIC/AUTORCC. `qt_add_resources` встраивает файлы в исполняемый файл; `aboutdialog.ui` обрабатывается `uic` автоматически.

### 4. Ресурсы и проверка встраивания

Файлы из `resources.qrc` доступны по псевдониму `:/icons/app.svg` и `:/text/about.txt`. Проверка `QFile(":/...").exists()` доказывает, что ресурс действительно попал в бинарник, а не лежит рядом.

### 5. Динамическая и статическая линковка

- **Динамическая** — приложение зависит от DLL/SO Qt; их нужно положить рядом (`windeployqt`, `linuxdeployqt`). Меньше размер, проще обновлять Qt, но нужен deploy.
- **Статическая** — библиотеки вкомпонованы в исполняемый файл. Один файл, но больше размер, сложнее лицензирование и пересборка; плагины (например, `qsqlite`) всё равно могут требовать внимания.

Для учебного проекта выбрана динамическая линковка: она показывает реальный процесс подготовки дистрибутива.

### 6. `windeployqt`

`windeployqt --release --compiler-runtime dist\DeployDemo.exe` копирует библиотеки Qt, плагины платформ, стилей, SQL, SSL и компиляторные DLL. Ключ `--compiler-runtime` важен для MinGW/MSVC: без него на чистой машине не хватит `libstdc++-6.dll` / `vcruntime`.

### 7. `linuxdeployqt`

`linuxdeployqt dist/DeployDemo -appimage` собирает AppImage: внутрь попадают Qt, плагины и системные библиотеки. Для Linux также важен `linuxdeploy`/`appimagetool`; в работе достаточно проверить наличие инструмента и получить папку с зависимостями.

### 8. Почему нельзя копировать библиотеки вручную

Ручное копирование пропускает плагины (`platforms/qwindows.dll`, `sqldrivers/qsqlite.dll`), ресурсы ICU, SSL и транзитивные зависимости. `windeployqt` знает о них и копирует по фактическим зависимостям.

### 9. Проверка дистрибутива

Приложение поддерживает `--self-check`: оно не показывает окно, проверяет окружение и пишет отчёт; код возврата `0` — всё в норме, `2` — есть отказ. Это позволяет проверить дистрибутив на чистой машине и в CI.

## Структура проекта

```
Lab16_DeployDemo/
├── .gitignore
├── CMakeLists.txt
├── DeployDemo.pro          # qmake-резерв для локальной проверки
├── main.cpp
├── mainwindow.h
├── mainwindow.cpp
├── aboutdialog.ui
├── resources.qrc
├── icons/app.svg
├── text/about.txt
├── scripts/
│   ├── deploy_windows.bat
│   └── deploy_linux.sh
├── packaging/DeployDemo.desktop
├── env.bat.example
└── README.md
```

## Сборка и запуск

### CMake (основной способ)

```bash
cmake -S . -B build-cmake -G Ninja \
      -DCMAKE_BUILD_TYPE=Release \
      -DCMAKE_PREFIX_PATH=C:/Qt/6.11.2/mingw_64
cmake --build build-cmake --parallel
```

Или открыть `CMakeLists.txt` в Qt Creator (Kit CMake) и собрать.

### qmake (резерв для проверки)

```bash
qmake DeployDemo.pro
mingw32-make
```

### Проверка окружения

```bash
DeployDemo.exe --self-check selfcheck.txt
```

### Дистрибутив

```bat
scripts\deploy_windows.bat
```

```bash
chmod +x scripts/deploy_linux.sh
./scripts/deploy_linux.sh
```

## Управление

| Действие | Как вызвать |
|----------|-------------|
| Проверить окружение | Кнопка «Проверить окружение» |
| О программе | Кнопка «О программе» |
| Самопроверка без окна | `DeployDemo --self-check [файл]` |
| Сборка дистрибутива | `scripts/deploy_windows.bat` / `deploy_linux.sh` |

## Пример работы

```
[REPORT] Версия Qt во время работы: 6.11.2
[REPORT] Версия Qt при сборке: 6.11.2
[REPORT] Путь поиска плагинов: C:/Qt/6.11.2/mingw_64/plugins
[REPORT] Каталог приложения: C:/work/dist
[REPORT] SQLite: драйвер QSQLITE доступен
[REPORT] Ресурс :/icons/app.svg: найден
[REPORT] Ресурс :/text/about.txt: найден
[REPORT] SSL: поддержка доступна
```

При отсутствии плагина:

```
[REPORT] SQLite: ОТКАЗ – драйвер QSQLITE не найден
```

Код возврата `--self-check` будет `2`.

## Разбор ошибок и их решений

**Ошибка 1. `Could not find a package configuration file provided by "Qt6"`.**
Причина: не задан `CMAKE_PREFIX_PATH`. Решение: указать путь к Kit (`C:/Qt/6.11.2/mingw_64`) или выбрать Kit в Qt Creator.

**Ошибка 2. `CMake Error: generator ... does not match`.**
Причина: каталог сборки создан другим генератором. Решение: удалить каталог и настроить заново.

**Ошибка 3. Приложение запускается, но нет иконки/текста.**
Причина: ресурсы не встроены (не подключён `resources.qrc`/`qt_add_resources`). Решение: проверить `QFile(":/...").exists()` и состав цели.

**Ошибка 4. На чистой машине `Qt6Core.dll not found`.**
Причина: не выполнен `windeployqt` или скопирован только `.exe`. Решение: запустить deploy-скрипт и проверить `dist`.

**Ошибка 5. Не работает SQLite в дистрибутиве.**
Причина: не скопирован `sqldrivers/qsqlite.dll`. Решение: `windeployqt` должен скопировать плагин; проверить `self-check`.

**Ошибка 6. Linux: `error while loading shared libraries`.**
Причина: не собраны зависимости/AppImage. Решение: `linuxdeployqt` или `linuxdeploy` + `appimagetool`; проверить `ldd`.

## Вывод

В ходе работы проект переведён на CMake, подключены модули Qt, встроены ресурсы и форма, реализована самопроверка окружения и подготовлены скрипты развёртывания для Windows и Linux. Показано, что дистрибутив — это не только `.exe`, но и библиотеки, плагины и ресурсы; `windeployqt`/`linuxdeployqt` автоматизируют этот процесс.

---

## Ответы на контрольные вопросы

**1. Как перевести проект с qmake на CMake?**
Создать `CMakeLists.txt`: `find_package(Qt6 ... COMPONENTS ...)`, `qt_standard_project_setup()`, `qt_add_executable(...)` со списком исходников, `target_link_libraries(... Qt6::Widgets ...)`. Формы и ресурсы подключаются через `qt_add_ui`/`qt_add_resources` или автоматически.

**2. Как подключить модуль Qt?**
Добавить его в `find_package(Qt6 REQUIRED COMPONENTS Widgets Sql Network ...)` и в `target_link_libraries` как `Qt6::Widgets`, `Qt6::Sql` и т. д.

**3. Как встроить файлы в исполняемый файл?**
Через `qt_add_resources(target "name" PREFIX "/" FILES ...)` или `.qrc` в `qt_add_executable`/`AUTORCC`. Доступ — по `:/путь`.

**4. Как понять, что ресурсы действительно встроены?**
Проверить `QFile(":/icons/app.svg").exists()` при запуске; файл должен находиться и при отсутствии исходного каталога рядом с `.exe`.

**5. Как собрать итоговую сборку из командной строки?**
`cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=...`, затем `cmake --build build --config Release --parallel`.

**6. Что делать при несовпадении генератора?**
Удалить каталог сборки (он содержит кэш генератора) и настроить заново с нужным `-G`.

**7. Как подготовить дистрибутив для Windows?**
Собрать Release, скопировать `.exe` в `dist`, выполнить `windeployqt --release --compiler-runtime dist\App.exe`. Проверить на машине без Qt.

**8. Почему нельзя просто скопировать библиотеки вручную?**
Потому что нужны плагины (`platforms`, `sqldrivers`, `styles`, `imageformats`), ICU/SSL и транзитивные зависимости; `windeployqt` определяет их автоматически.

**9. Как понять, чего не хватает в дистрибутиве?**
Запустить `--self-check`, посмотреть отчёт (плагины, SQL, SSL, ресурсы), проверить `ldd`/Dependency Walker, запустить на чистой машине.

**10. Как подготовить дистрибутив для Linux?**
Собрать Release, скопировать бинарник в `dist`, запустить `linuxdeployqt dist/App -appimage` (или `linuxdeploy` + `appimagetool`), проверить `ldd`.

**11. Чем статическая линковка отличается от динамической?**
Статическая включает библиотеки в исполняемый файл (большой размер, один файл, сложнее обновление/лицензии); динамическая использует DLL/SO (меньше размер, нужен deploy, проще обновлять Qt).

**12. Как проверить пригодность дистрибутива?**
Скопировать `dist` на машину без Qt; запустить `--self-check` и GUI; проверить создание БД, ресурсы, SSL, отсутствие ошибок загрузки плагинов.

**13. Как подключить форму `.ui`?**
Добавить её в `qt_add_executable`/`qt_add_ui`; CMake запустит `uic`, создаст `ui_*.h`, который включается в код окна.

**14. Как отличить ошибку сборки от ошибки deploy?**
Ошибка сборки — сообщение компилятора/CMake до появления `.exe`; ошибка deploy — `.exe` собран, но на чистой машине не хватает DLL/плагинов, появляются сообщения загрузчика/Qt.

---

## Ссылка на Git-репозиторий

`https://github.com/<ваш-логин>/DeployDemo` — замените на реальный адрес после публикации.
