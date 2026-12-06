#include "botw/teardown.h"

extern "C" bool fn_02c02b50(void* p) { return false; }

extern "C" bool fn_02c02b58(void* p) { return false; }

extern "C" bool fn_02c02b68(void* p) { return true; }

extern "C" void fn_02c02b74(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_02c02cf0(void* p) { return (char*)p + 1344; }

extern "C" void* fn_02c02cf8(void* p) { return (char*)p + 1372; }

extern "C" void* fn_02c02d00(void* p) { return (char*)p + 1372; }

namespace {
struct OneShotValueTarget {
    unsigned char unknown_0[0x53C];
    int value;
};
} // namespace

extern "C" void fn_02c02d08(void* object, int value) {
    OneShotValueTarget* self = static_cast<OneShotValueTarget*>(object);
    if (value != 0 && self->value == 0) {
        self->value = value;
    }
}

extern "C" void fn_02c02d24(void* object, void* other) {
    if (other) {
        *(int*)other = *(int*)((char*)object + 1340);
    }
}

extern "C" int fn_02c02d38(void* object) {
    *(int*)((char*)object + 268) = 5;
    return 1;
}

extern "C" unsigned data_1050fd04;

extern "C" float data_1050fd08;

extern "C" float data_1050fd0c;

extern "C" unsigned data_1050fd10;

extern "C" const float data_101bef44;

extern "C" const float data_101bef48;

extern "C" void fn_02c02d48() {
    data_1050fd04 = 0;
    data_1050fd08 = data_101bef44;
    data_1050fd0c = data_101bef48;
    data_1050fd10 = 0x8004efu;
}
