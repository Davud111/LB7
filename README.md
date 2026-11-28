# ЛР7 — варіант 1. Чисельне інтегрування

C++20, статична бібліотека IntegrationLib, IntegrationDemo, AntipatternDemo, IntegrationTests (Google Test). Методи: середніх прямокутників, трапецій, Сімпсона. integrationError повертає абсолютну різницю двох наближень, а не гарантовану межу похибки.

## Контракт
- Межі скінченні, a < b; ширина скінченна; крок не нульовий.
- 1 ≤ n ≤ 1 000 000 для окремих методів; для Сімпсона та IntegrationTask n парне.
- Точність скінченна та додатна: це допуск для оцінки результату, а не автоматичний адаптивний алгоритм.
- Вказівник функції не нульовий; значення функції й обчислені результати скінченні.
- IntegrationException (std::runtime_error) → InvalidIntervalException, InvalidAccuracyException, InvalidPartitionException (count), NonFiniteValueException. Стандартні invalid_argument, overflow_error, underflow_error, logic_error.
- setParameters: strong, спочатку перевірки, потім присвоєння та скидання старого результату. computeAll: strong, тимчасова структура та фіксація після успіху всіх трьох методів. Гетери позначено noexcept, крім results(), який перевіряє наявність результату. Зовнішні побічні ефекти переданої функції не відкочуються.

## Збирання (Windows x64)
Розпакуйте в C:\LR7 так, щоб CMakeLists.txt був безпосередньо в цій папці. Відкрийте x64 Native Tools Command Prompt for VS.

```cmd
cd /d C:\LR7
set "VCPKG_ROOT=C:\Program Files\Microsoft Visual Studio\18\Community\VC\vcpkg"
vcpkg x-update-baseline --add-initial-baseline
cmake --preset x64-debug
cmake --build --preset x64-debug
build\IntegrationDemo.exe
build\AntipatternDemo.exe
build\IntegrationTests.exe
ctest --test-dir build --output-on-failure
```
Якщо vcpkg встановлено в іншій папці, змініть VCPKG_ROOT на фактичний шлях. Для окремої демонстрації дефекту без редагування коду:
```cmd
cmake --preset x64-debug -B build-bug -DLR7_INJECT_BUG=ON
cmake --build build-bug
build-bug\IntegrationTests.exe --gtest_filter=IntegrationTaskTest.ComputePreservesState
build\IntegrationTests.exe
```
Негативний тест має завершитися FAILED; правильна збірка залишається незмінною, повторний запуск має пройти 15 тестів. Не публікуйте build, build-bug, .vs, out, vcpkg_installed. Публікуйте маніфест після додавання baseline.

## RAII
Очікуваний порядок: ENTER level1, ENTER level2, ENTER level3, EXIT level3, діагностика level2, EXIT level2, EXIT level1, обробник main. Фактичний запуск демонстрації в Linux підтвердив цей порядок. ScopeLogger має noexcept-деструктор, а локальні об’єкти керуються автоматично. У Windows повторіть перевірку.

## Антипатерни
int та std::string не перехоплюються std::exception, але перехоплюються catch (...). Стандартні та власні класи винятків з єдиним інтерфейсом what() зручніші для бібліотеки. throw ex; через базове посилання зрізає похідний тип, throw; зберігає його.

## Перевірки
У Linux зібрано бібліотеку та демонстрації без Google Test; контрольна програма підтвердила наближення і збереження стану, а в дефектній збірці виявила порушення. Повний Google Test потребує встановлення gtest через vcpkg на Windows; результати не вигадано.
