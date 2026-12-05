#include "botw/teardown.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0211dd8c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned data_1049fd6c;

extern "C" float data_1049fd70;

extern "C" float data_1049fd74;

extern "C" unsigned data_1049fd78;

extern "C" const float data_10026ec4;

extern "C" const float data_10026ec8;

extern "C" void fn_0211dde0() {
    data_1049fd6c = 0;
    data_1049fd70 = data_10026ec4;
    data_1049fd74 = data_10026ec8;
    data_1049fd78 = 0x8004efu;
}
