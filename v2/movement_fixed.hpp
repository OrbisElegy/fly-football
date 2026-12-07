#include <cstdlib>
inline int movement_test_choice() {
    const char* value=std::getenv("MOVEMENT_OPTION");
    return value?std::atoi(value):0;
}
#define MOVEMENT_TEST_CHOICE movement_test_choice()
