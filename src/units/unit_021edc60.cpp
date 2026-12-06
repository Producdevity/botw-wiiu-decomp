#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_021eda84(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02201184(void*, const void*);

extern "C" unsigned char data_1004dbc4[];

extern "C" void* fn_021eda8c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(104);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02201184(storage, a);
    *(const void**)((char*)storage + 12) = data_1004dbc4;
    *(unsigned*)((char*)storage + 100) = 0;
    return storage;
}

extern "C" void fn_022012c0(void* object, unsigned flags);

extern "C" void fn_021edaf8(void* object, unsigned flags) {
    teardown::destroy<fn_022012c0, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02201e5c(void*);

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1004dbb0;

namespace {
struct MemberPairBinder {
    char unknown_0[0x64];
    char member_64[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_021edb5c(void* object) {
    Pair pair;

    fn_02201e5c(object);
    pair.second = &data_10263910;
    pair.first = &data_1004dbb0;
    fn_030e9c7c(object, static_cast<MemberPairBinder*>(object)->member_64, &pair.first);
}

extern "C" bool fn_021edcb4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021edcc0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021edccc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021edcd8(void*) { return false; }

extern "C" bool fn_021edce0(void*) { return false; }

extern "C" bool fn_021edce8(void* p) { return true; }

extern "C" bool fn_021edcf0(void* p) { return false; }

extern "C" bool fn_021edcf8(void* p) { return false; }

extern "C" bool fn_021edd00(void*) { return true; }

extern "C" void fn_021edd08(void*) {}

extern "C" void* fn_021edd0c(void*, void*) { return 0; }

extern "C" int fn_021edd14(const void*) { return 0; }

extern "C" bool fn_021edd1c(void*, void*, void*) { return true; }

extern "C" void* fn_021edd24(const void*) { return 0; }

extern "C" bool fn_021edd2c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021edd40(void*) {}

extern "C" void* fn_021edd44(const void*, unsigned int) { return 0; }

extern "C" bool fn_021edd4c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104888f4, data_104888f8, data_1004dba0, Pointer,
                            data_104888e4, data_104888e8, data_1004db90, Pointer, data_10485ed4,
                            data_10486d3c, data_1004db80, Pointer, data_10485ed0, data_10486d38,
                            data_1004db70);

extern "C" bool fn_021edd54(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
