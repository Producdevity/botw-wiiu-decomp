#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02c1fb14(void* storage) {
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

typedef int s32;

extern "C" int fn_0434b1e0(void*);

extern "C" int fn_0434b258(int);

extern "C" s32 fn_02c20280(s32 handle) {
    s32 result = 0;

    if (handle != 0 && fn_0434b258(handle) != 1) {
        result = fn_0434b1e0((void*)handle);
    }
    return result;
}

extern "C" bool fn_02c202d8(int value) { return value != 0; }

extern "C" bool fn_02c20374(int value) { return value / 10000 == 150; }

typedef unsigned int u32;

extern "C" s32 data_10463dcc;

extern "C" u32 data_10463dd0;

extern "C" s32 fn_02c2092c(void) {
    s32 valid = 1;
    if (fn_0434b258(data_10463dcc) != data_10463dd0) {
        valid = 0;
        data_10463dcc = 0;
    }
    return valid;
}

extern "C" int fn_035ff100(void*);

extern "C" void* data_1047b054;

extern "C" s32 fn_02c20984(void) {
    s32 result = 0;
    if (fn_035ff100(data_1047b054) == 0) {
        result = 1;
    }
    return result;
}

namespace {
struct Object {
    char unknown_0[0x224];
    unsigned int counter;
};
} // namespace

extern "C" void fn_02c204e0(void*, void*);

extern "C" void fn_02c20f0c(void* object) {
    ((Object*)object)->counter += 1;
    if (((Object*)object)->counter >= 3) {
        fn_02c204e0(object, 0);
        ((Object*)object)->counter = 0;
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486ff8, data_10490b28, data_101c0f5c, Token,
                            data_10486208, data_10490b24, data_101c0f1c, Token, data_104861f8,
                            data_10490b20, data_101c0f0c);

extern "C" bool fn_02c21c64(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
