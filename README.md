# Менеджер питания

Приложение для организации питания. В нём можно создавать рецепты
и составлять персонализированные планы питания. Для одного профиля
можно сохранить несколько планов.

## Инструменты

- CMake — сборка проекта.
- Qt 6 Widgets — графический интерфейс.
- GoogleTest — тесты ядра.
- Doxygen — документация классов и HTML-отчёт о тестах.


## Запуск

Выполните команды из папки проекта:

```bash
cmake -S . -B build-gui -DBUILD_GUI=ON "-DCMAKE_PREFIX_PATH=$(brew --prefix qtbase)"
cmake --build build-gui
open build-gui/nutrition_app.app
```

Приложение собирается в `build-gui/nutrition_app.app`.

## Тесты и документация

Из папки проекта соберите и запустите тесты, затем сгенерируйте документацию:

```bash
cmake -S . -B build-tests -DBUILD_TESTING=ON
cmake --build build-tests
NO_COLOR=1 ctest --test-dir build-tests --output-on-failure --no-tests=error \
  --output-log "$PWD/docs/test-results.txt"
doxygen Doxyfile
```

- Исполняемый файл тестов — `build-tests/tests/nutrition_tests`.
- Документация классов — [`docs/html/index.html`](docs/html/index.html).
- HTML-отчёт Doxygen о тестах — [`docs/html/testreport.html`](docs/html/testreport.html).
