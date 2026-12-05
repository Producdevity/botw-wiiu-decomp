#include "botw/teardown.h"

extern "C" void fn_03788ec4(void* object) {
    *(int*)object = 0;
    *(unsigned char*)((char*)object + 4) = 0;
}

extern "C" int fn_03788ed4(void* p) { return -1; }

extern "C" bool fn_03788edc(void* p) { return false; }

extern "C" bool fn_03788ee4(void* p) { return false; }

extern "C" void fn_030bb79c(void* object, unsigned flags);

extern "C" void fn_03788f20(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030bb79c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_03788f74(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" unsigned data_10559798;

extern "C" float data_1055979c;

extern "C" float data_105597a0;

extern "C" unsigned data_105597a4;

extern "C" const float data_103196e0;

extern "C" const float data_103196e4;

extern "C" void fn_0378991c() {
    data_10559798 = 0;
    data_1055979c = data_103196e0;
    data_105597a0 = data_103196e4;
    data_105597a4 = 0x8004efu;
}
