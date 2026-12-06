#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0222547c(void*, const void*);

extern "C" unsigned char data_10056800[];

extern "C" void* fn_02215490(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0222547c(storage, a);
    *(const void**)((char*)storage + 12) = data_10056800;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_022254ec(void* object, unsigned flags);

extern "C" void fn_022154fc(void* object, unsigned flags) {
    teardown::destroy<fn_022254ec, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02225540(void*);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100567d0;

namespace {
struct MemberPairBinder {
    char unknown_0[0x24];
    char member_24[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02215570(void* object) {
    Pair pair;

    fn_02225540(object);
    pair.second = &data_10263910;
    pair.first = &data_100567d0;
    fn_030ea23c(object, static_cast<MemberPairBinder*>(object)->member_24, &pair.first);
}

extern "C" unsigned data_104ad158;

extern "C" float data_104ad15c;

extern "C" float data_104ad160;

extern "C" unsigned data_104ad164;

extern "C" const float data_100567e8;

extern "C" const float data_100567ec;

extern "C" void fn_022155c4() {
    data_104ad158 = 0;
    data_104ad15c = data_100567e8;
    data_104ad160 = data_100567ec;
    data_104ad164 = 0x8004efu;
}

extern "C" bool fn_02215604(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02215610(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0221561c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02215628(void*) { return false; }

extern "C" bool fn_02215630(void*) { return false; }

extern "C" bool fn_02215638(void* p) { return true; }

extern "C" bool fn_02215640(void* p) { return false; }

extern "C" bool fn_02215648(void* p) { return false; }

extern "C" bool fn_02215650(void*) { return true; }

extern "C" void fn_02215658(void*) {}

extern "C" void* fn_0221565c(void*, void*) { return 0; }

extern "C" int fn_02215664(const void*) { return 0; }

extern "C" bool fn_0221566c(void*, void*, void*) { return true; }

extern "C" void* fn_02215674(const void*) { return 0; }

extern "C" bool fn_0221567c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02215690(void*) {}

extern "C" void* fn_02215694(const void*, unsigned int) { return 0; }

extern "C" bool fn_0221569c(void*, const void*) { return true; }

extern "C" const float data_100567f0;

extern "C" float fn_022156a4(void* p) { return data_100567f0; }
