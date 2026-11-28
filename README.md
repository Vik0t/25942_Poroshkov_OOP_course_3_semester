# Основы ООП — занятия 1–13

Классные работы находятся в `classwork/`, домашние решения — в папках
`1_task`–`13_task`. В занятиях 6–8, где условия описывают продолжение работы
с одним датчиком, отдельно вынесены примеры для семинара, а итоговый код и тесты
оставлены в папках заданий.

| Занятие | В классе | Домашняя работа / итоговая версия |
| --- | --- | --- |
| 01 | [01.I](classwork/01/source.cpp): флаги компилятора и раздельные компиляция и линковка | [01.II](1_task): обычное и модифицированное сложение с консольным вводом |
| 02 | [02.I–III](classwork/02/main.cpp): ссылки, `const`, одинаковые имена в разных пространствах имён, перегрузки | [02.IV](2_task): шаблоны обеих функций |
| 03 | [03.I](classwork/03/arithmetic.cpp): отдельный тип результата; [03.II–III](classwork/03/memory.cpp): динамическая память, висячий указатель, умные указатели | [03.IV](3_task): четыре контейнера, три формы `for`, таблица Markdown |
| 04 | [04.I](classwork/04/main.cpp): чтение, частоты и суммы | [04.II](4_task/1.cpp): бинарная операция и пересечение частот |
| 05 | [05.I](classwork/05/flat): плоский CMake-проект; [05.II–IV](classwork/05): отдельная библиотека, GoogleTest, опция сборки тестов | [05.V](5_task): шаблонные функции и тесты |
| 06 | [Демонстрация 06.I–II](classwork/06/main.cpp): создание, копирование, присваивание и нормализация | [06.I–III](6_task): датчик с динамической историей и тестами |
| 07 | [Обычный класс](classwork/07): `const`, счётчик, ID и время жизни | [07.I–VI](7_task): шаблонный класс, отдельные программы из 07.III, исключения и ввод/вывод |
| 08 | [Демонстрация 08.I](classwork/08/main.cpp): копирование и перемещение | [08.I–II](8_task): обе операции перемещения и тесты с fixture |
| 09 | [Автор и историк](classwork/09) — дружественные функции и методы | [09.I–III](9_task) — калибровка, производитель, настройщик и метеостанция |
| 10 | [Human_basic и Human_alive](classwork/10) — наследование и доступ к полям | [10.I](10_task) — медицинский и беспроводной термометры |
| 11 | [Student](classwork/11) — перегрузки, `using` и `delete` | [11.I](11_task) — ромбовидное и виртуальное наследование |
| 12 | [Массивы объектов и указателей](classwork/12) — виртуальные методы и срезка | [12.I–II](12_task) — полиморфизм и документация Doxygen |
| 13 | [Университеты и выпускники](classwork/13) — фабричный метод | [13.I](13_task) — поставщики термометров и расчёт стоимости заказа |

Разметка 02.IV, 03.IV и 04.II как домашней работы взята из
[Google Classroom](https://classroom.google.com/u/1/w/ODY5NDAzNjExMzI3/t/all).
Индивидуальные параметры взяты из публикаций курса и [Shared](https://docs.google.com/document/d/1IWb-OofsMih8_lI1ig5Glhbpdy7k5w1RA1_EBRVzUTY/edit).
В исходниках используются явные типы.

## Классные работы

Из корня репозитория:

```sh
cmake -S classwork -B build/classwork
cmake --build build/classwork --config Debug
```

Имена программ указаны в [CMakeLists.txt](classwork/CMakeLists.txt).
`classwork_04` запускается с рабочей папкой `build/classwork`, куда CMake копирует
два входных файла. В Visual Studio программы находятся в подпапке `Debug`.

Для 01.I отдельно выполни компиляцию и линковку из корня репозитория
(`cl` запускается в Developer Command Prompt):

```bat
mkdir build\compiler
cl /std:c++17 /EHsc /W4 /WX /DDEBUG_LOG /c classwork\01\source.cpp /Fobuild\compiler\source.obj
link build\compiler\source.obj /OUT:build\compiler\classwork_01.exe
```

То же на GCC/Clang:

```sh
mkdir -p build/compiler
c++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -DDEBUG_LOG -c classwork/01/source.cpp -o build/compiler/source.o
c++ build/compiler/source.o -o build/compiler/classwork_01
```

Для 05.I и 05.II–IV используй отдельные папки сборки:

```sh
cmake -S classwork/05/flat -B build/classwork-05-flat
cmake --build build/classwork-05-flat --config Debug
cmake -S classwork/05 -B build/classwork-05
cmake --build build/classwork-05 --config Debug
ctest --test-dir build/classwork-05 -C Debug --output-on-failure
```

Второй способ запустить тесты — открыть сам `unit_tests`. Программа
`failure_demo` намеренно завершается с ошибкой: `EXPECT_EQ` даёт тесту
дойти до второй проверки, `ASSERT_EQ` останавливает текущий тест.
На Windows с Visual Studio оба файла находятся в `build/classwork-05/tests/Debug`.
Вариант 05.IV без тестов: при конфигурации укажи `-DBUILD_TESTS=OFF`.

## Домашние работы

Задания 1–4 можно собрать из папки задания командой
`c++ -std=c++17 *.cpp -o app` (на Windows с MSVC — `cl /std:c++17 /EHsc *.cpp /Feapp.exe`).
Задание 3 пишет таблицу в `README.md` текущей папки; задание 4 ищет
входные файлы в текущей папке, поэтому запускай его из `4_task`.

Пример сборки и проверки для заданий 5–10 (подставь нужный номер):

```sh
cmake -S 7_task -B build/home-07
cmake --build build/home-07 --config Debug
ctest --test-dir build/home-07 -C Debug --output-on-failure
```

У задания 7 четыре отдельные программы:

- `lifetime_demo` — пример преподавателя из 07.III: (0 → 1 → 2 → 3 → 2 → 1 → 0).
  Внутренний датчик скрывает имя внешнего, но до выхода из блока живут оба.
- `containers_demo` — по четыре датчика в `vector`, `list` и `set`.
  При `reserve(4)` вектор не перераспределяет память во время четырёх вставок.
  В каждом блоке четыре вызова конструктора и четыре вызова деструктора.
- `app` — проверка ввода и повторная попытка после исключения.
- `non_template_demo` — [нешаблонный датчик на `double`](7_task/non_template):
  геттеры, счётчик, ID, копирование, ввод/вывод и те же классы исключений.

Задания 11–13 собираются теми же командами CMake, без шага `ctest`.
В каждой папке есть цель `app`. Задание 13 использует классы из `12_task`.
В примере у трёх поставщиков запрашивается цена партии из пяти термометров.
Цены условные.

Для 12.II установи Doxygen до настройки CMake и собери документацию.

```sh
cmake -S 12_task -B build/home-12
cmake --build build/home-12 --target documentation
```

Открой `build/home-12/docs/html/hierarchy.html`. Описания классов и методов
находятся в [thermometer.dox](12_task/thermometer.dox).
