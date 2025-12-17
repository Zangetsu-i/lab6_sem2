#include "utils_random.h"
#include <cstdlib>

double randomDouble01_100() {
    return (std::rand() % 10001) / 100.0;
}
