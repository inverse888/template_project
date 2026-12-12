# %{ProjectName}

Проект сгенерирован мастером "Тестовый шаблонный проект".

## Сборка

```
mkdir build && cd build
cmake ..
cmake --build .
ctest
```

## CMake-функции

Цели создаются функциями из `cmake/modules/CAAdd*.cmake` (подключаются через `CleanArchitecture.cmake`):
`ca_add_library`, `ca_add_interface`, `ca_add_executable`, `ca_add_test`.

```
ca_add_library(table_view
    SOURCES table_view.cpp
    HEADERS table_view.h
    UI table_view.ui
    DEPS QtLib itable_view
)
```
