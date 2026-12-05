#include "botw/teardown.h"

extern "C" void fn_03a28f80(void* object, unsigned flags);

extern "C" void fn_03a2b8ac(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03a28f80, 0, 0>(object, release_flags);
}

extern "C" const float data_1035bdd4;

extern "C" const float data_1035bdcc;

extern "C" void fn_03a2c254(void* p, float v) {
    if (!(data_1035bdd4 > v) && !(v > data_1035bdcc))
        *(float*)((char*)p + 36) = v;
}

extern "C" void fn_03a2c27c(void* p, float v) {
    if (!(data_1035bdd4 > v) && !(v > data_1035bdcc))
        *(float*)((char*)p + 48) = v;
}

extern "C" const float data_1035be38;

extern "C" void fn_03a2c2a4(void* p, float v) {
    if (!(data_1035bdd4 > v) && !(v > data_1035be38))
        *(float*)((char*)p + 52) = v;
}

extern "C" void fn_03a2c324(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03a28f80, 0, 0>(object, release_flags);
}
