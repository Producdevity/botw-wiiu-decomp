#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02216e94(void*, const void*);

extern "C" unsigned char data_10057044[];

extern "C" void* fn_0221726c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(100);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02216e94(storage, a);
    *(const void**)((char*)storage + 12) = data_10057044;
    *(unsigned*)((char*)storage + 96) = 0;
    return storage;
}

extern "C" void fn_02216f28(void* object, unsigned flags);

extern "C" void fn_022172d8(void* object, unsigned flags) {
    teardown::destroy<fn_02216f28, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02216ff0(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10057030;

namespace {
struct MemberPairBinder {
    char unknown_0[0x60];
    char member_60[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_0221733c(void* object) {
    Pair pair;

    fn_02216ff0(object);
    pair.second = &data_10263910;
    pair.first = &data_10057030;
    fn_030e9b44(object, static_cast<MemberPairBinder*>(object)->member_60, &pair.first);
}

extern "C" unsigned data_104ad1c8;

extern "C" float data_104ad1cc;

extern "C" float data_104ad1d0;

extern "C" unsigned data_104ad1d4;

extern "C" const float data_1005703c;

extern "C" const float data_10057040;

extern "C" void fn_02217390() {
    data_104ad1c8 = 0;
    data_104ad1cc = data_1005703c;
    data_104ad1d0 = data_10057040;
    data_104ad1d4 = 0x8004efu;
}

extern "C" bool fn_022173d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022173dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022173e8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022173f4(void*) { return false; }

extern "C" bool fn_022173fc(void*) { return false; }

extern "C" bool fn_02217404(void* p) { return true; }

extern "C" bool fn_0221740c(void* p) { return false; }

extern "C" bool fn_02217414(void* p) { return false; }

extern "C" bool fn_0221741c(void*) { return true; }

extern "C" void fn_02217424(void*) {}

extern "C" void* fn_02217428(void*, void*) { return 0; }

extern "C" int fn_02217430(const void*) { return 0; }

extern "C" bool fn_02217438(void*, void*, void*) { return true; }

extern "C" void* fn_02217440(const void*) { return 0; }

extern "C" bool fn_02217448(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0221745c(void*) {}

extern "C" void* fn_02217460(const void*, unsigned int) { return 0; }

extern "C" bool fn_02217468(void*, const void*) { return true; }
