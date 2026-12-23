# Организация и структуры данных

В терминале macOS (Apple Clang) перейдите в папку работы и выполните команду.

| Папка и тема | Сборка и запуск | Ввод |
|---|---|---|
| [1_1pract](1_1pract) · Список игрушек | `clang++ -std=gnu++17 1_1pract.cpp && ./a.out` | Enter → `3` покажет список из `data.bin`. `6` перезапишет файл, `7` — выход. |
| [1_2pract](1_2pract) · Дек (блины) | `clang++ -std=gnu++17 1_2pract.cpp && ./a.out` | Число внуков от 1 до 25, например `3`. |
| [2_1pract](2_1pract) · Алгоритм Дейкстры | `clang++ -std=gnu++17 -ftrivial-auto-var-init=zero adjacency_list.cpp && ./a.out list.txt` | Список смежности из `list.txt`. |
| [2_1pract](2_1pract) · Алгоритм Флойда | `clang++ -std=gnu++17 adjacency_matrix.cpp && ./a.out matrix.txt` | Матрица смежности из `matrix.txt`. |
| [3_1pract](3_1pract) · Сортировки | `clang++ -std=gnu++17 -ftrivial-auto-var-init=zero main.cpp && ./a.out` | Выберите метод (1–4) и число элементов из `test_numbers.txt` (10–200 000). Например, `4`, затем `100`. Выход — `5`. |
