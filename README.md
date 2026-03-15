# Qt Messenger

Простой мессенджер на Qt 6, QML и WebSockets.

## Возможности

- GUI-клиент на QML
- WebSocket-сервер
- список активных пользователей
- отправка сообщений в общий чат
- ввод имени при входе

## Стек

- C++
- Qt 6
- QML / Qt Quick
- Qt WebSockets
- CMake

---

# Структура проекта

```text
client/         > клиентская логика
server/         > серверная логика
ui/             > QML интерфейс
main.cpp        > точка входа
CMakeLists.txt  > конфигурация сборки
resources.qrc   > Qt ресурсы
```
# Запуск
Флаг --server запускает сервер для приёма сообщений от клиентов, запуск без флага запускает приложение в режиме клиента.

При запуске вне IDE QT Creator будут необходимы библиотеки QT && QML.

## Linux
Сбилдить:
```bash
cmake -S . -B build
```
```bash
cmake --build build
```
Если нет зависимостей QT, в корневой папке:
```bash
linuxdeployqt build/messenger -qmldir=ui
```

## Windows
Сбилдить:
```bash
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="C:/Qt/6.10.2/mingw_64"
```
```bash
cmake --build build
```
Предварительно установив QT, в корневой папке:
```bash
C:\Qt\6.10.2\mingw_64\bin\windeployqt.exe --qmldir .\ui .\build\messenger.exe
```

