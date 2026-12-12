#include "Tests.h"

#ifdef _WIN32
#include <windows.h>
#endif

/**
 * @brief запускает модульные тесты
 * @return 0 если все тесты пройдены иначе 1
 */
int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    return Tests::runAll() == 0 ? 0 : 1;
}
