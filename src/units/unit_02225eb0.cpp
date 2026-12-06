#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" bool fn_02225c90(void* p) { return false; }

extern "C" const float data_1005ab78;

extern "C" float fn_02225c98(void* p) { return data_1005ab78; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0222547c(void*, const void*);

extern "C" unsigned char data_1005ad38[];

extern "C" void* fn_02225ca4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0222547c(storage, a);
    *(const void**)((char*)storage + 12) = data_1005ad38;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_022254ec(void* object, unsigned flags);

extern "C" void fn_02225d10(void* object, unsigned flags) {
    teardown::destroy<fn_022254ec, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02225540(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1005ad14;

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

extern "C" void fn_02225e5c(void* object) {
    Pair pair;

    fn_02225540(object);
    pair.second = &data_10263910;
    pair.first = &data_1005ad14;
    fn_030e9b44(object, static_cast<MemberPairBinder*>(object)->member_24, &pair.first);
}

extern "C" unsigned data_104adf68;

extern "C" float data_104adf6c;

extern "C" float data_104adf70;

extern "C" unsigned data_104adf74;

extern "C" const float data_1005ad24;

extern "C" const float data_1005ad28;

extern "C" void fn_02225eb0() {
    data_104adf68 = 0;
    data_104adf6c = data_1005ad24;
    data_104adf70 = data_1005ad28;
    data_104adf74 = 0x8004efu;
}

extern "C" bool fn_02225ef0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02225efc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02225f08(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02225f14(void*) { return false; }

extern "C" bool fn_02225f1c(void*) { return false; }

extern "C" bool fn_02225f24(void* p) { return true; }

extern "C" bool fn_02225f2c(void* p) { return false; }

extern "C" bool fn_02225f34(void* p) { return false; }

extern "C" bool fn_02225f3c(void*) { return true; }

extern "C" void fn_02225f44(void*) {}

extern "C" void* fn_02225f48(void*, void*) { return 0; }

extern "C" int fn_02225f50(const void*) { return 0; }

extern "C" bool fn_02225f58(void*, void*, void*) { return true; }

extern "C" void* fn_02225f60(const void*) { return 0; }

extern "C" bool fn_02225f68(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02225f7c(void*) {}

extern "C" void* fn_02225f80(const void*, unsigned int) { return 0; }

extern "C" bool fn_02225f88(void*, const void*) { return true; }

extern "C" const float data_1005ad2c;

extern "C" float fn_02225f90(void* p) { return data_1005ad2c; }
