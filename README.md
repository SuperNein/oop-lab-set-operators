
# Множество объектов с динамическим массивом и перегрузкой операторов

**Лабораторная работа 3**

---

**Тема:** Динамический массив, ручное управление памятью, правило пяти, copy-and-swap, перегрузка операторов

**Вариант №15:** `Matrix2x2` — фиксированная матрица 2×2. Неотсортированное множество `Matrix2x2Set` с шагом роста вместимости +4 и удалением через swap-with-last.

**Стандарт языка:** C++20  
**Система сборки:** CMake 3.20+  
**Тестирование:** Google Test  
**Санитайзеры:** AddressSanitizer, UndefinedBehaviorSanitizer

**Ограничения:**
Запрещено использовать шаблоны, контейнеры STL, умные указатели, `std::string`, `std::array`, `std::span` и `std::optional`. Управление динамической памятью осуществляется вручную (`new[]` / `delete[]`).

---

## Особенности реализации

- Покомпонентное сравнение матриц с абсолютной погрешностью `EPS = 1e-9`.
- Линейный поиск элементов в неотсортированном массиве.
- Рост capacity динамического массива с шагом +4.
- Удаление элементов без сохранения порядка (swap-with-last).
- Реализация правила пяти и идиомы copy-and-swap.
- Операции объединения, пересечения и разности множеств.

---

## Сборка и запуск

### Требования

- Компилятор с поддержкой C++20
- CMake 3.20+
- Google Test

Все команды выполняются из корневой директории проекта.

### 1. Конфигурация проекта

Создание папки сборки `build` и загрузка зависимостей:

```bash
cmake -B build
```

### 2. Компиляция

Собрать сразу весь проект (основная программа `app` и тесты `app_tests`):

```bash
cmake --build build
```

- Только основную программу:

```bash
cmake --build build --target app
```

- Только тесты:

```bash
cmake --build build --target app_tests
```

### 3. Запуск

#### Основная программа

- **Linux / macOS:**

```bash
./build/app
```

- **Windows (PowerShell / cmd):**

```powershell
.\build\app.exe
# Или для конфигурации Visual Studio:
.\build\Debug\app.exe
```

#### Запуск тестов Google Test

- **Linux / macOS:**

```bash
./build/app_tests
```

- **Windows:**

```powershell
.\build\app_tests.exe
# Или для конфигурации Visual Studio:
.\build\Debug\app_tests.exe
```

#### Запуск тестов через CTest

```bash
ctest --test-dir build --output-on-failure
```

Для многоконфигурационных генераторов (например, Visual Studio):

```bash
ctest --test-dir build -C Debug --output-on-failure
```

### 4. Сборка с санитайзерами

Для обнаружения ошибок работы с памятью и неопределённого поведения предусмотрена опция `ENABLE_SANITIZERS`.

Поддерживаются GCC, Clang и AppleClang при наличии соответствующих библиотек санитайзеров. MSVC и clang-cl данной конфигурацией не поддерживаются.

```bash
cmake -B build-asan -DENABLE_SANITIZERS=ON
cmake --build build-asan
ctest --test-dir build-asan --output-on-failure
```

Запуск основной программы с санитайзерами (Linux / macOS):

```bash
./build-asan/app
```

По умолчанию санитайзеры отключены.

---

## Стратегия роста и фрагментация памяти

Основная программа демонстрирует рост динамического массива при добавлении 1000 уникальных элементов.

```text
Capacity growth demonstration:
> Size: 1000
> Capacity: 1000
> Allocations: 250
> Copied elements: 124500
```

Рост вместимости с шагом +4 ограничивает объём неиспользуемого пространства при последовательном добавлении элементов, но приводит к частым перевыделениям памяти и копированиям.

Частое выделение и освобождение блоков памяти может способствовать внешней фрагментации кучи.

---

## Структура проекта

```text
oop-lab-set-operators/
├── .gitignore
├── CMakeLists.txt
├── README.md
├── include/
│   ├── matrix.hpp           # Объявление Matrix2x2
│   └── matrix_set.hpp       # Объявление Matrix2x2Set
├── src/
│   ├── matrix.cpp           # Реализация Matrix2x2
│   ├── matrix_set.cpp       # Реализация Matrix2x2Set
│   └── main.cpp             # Демонстрация роста массива
└── tests/                   # Google Test
    ├── test_matrix.cpp
    └── test_matrix_set.cpp
```

---

Объектно-ориентированное программирование

Семестр 3. Лабораторная работа 3
