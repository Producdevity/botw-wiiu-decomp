#include "botw/teardown.h"

extern "C" void fn_02b25b68(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_1050a510;

extern "C" float data_1050a514;

extern "C" float data_1050a518;

extern "C" unsigned data_1050a51c;

extern "C" const float data_101ac09c;

extern "C" const float data_101ac0a0;

extern "C" void fn_02b25e94() {
    data_1050a510 = 0;
    data_1050a514 = data_101ac09c;
    data_1050a518 = data_101ac0a0;
    data_1050a51c = 0x8004efu;
}
