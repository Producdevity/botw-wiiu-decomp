#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

// Observed behavior: 32-bit modular subtraction. Original type and symbol names are unknown.
extern "C" unsigned fn_020b8148(unsigned left, unsigned right) { return left - right; }

typedef int s32;

extern "C" int fn_020b89e8(void*);

extern "C" void fn_020b9610(void*);

extern "C" void fn_020b9920(void*);

extern "C" void fn_020b9a68(void*);

namespace {
struct Object {
    char padding_0[0x278];
    s32 flags;
};
} // namespace

extern "C" void fn_020b9c84(void* object) {
    ((Object*)object)->flags &= ~0x80;
    if (fn_020b89e8(object) != 0) {
        fn_020b9610(object);
        fn_020b9920(object);
        fn_020b9a68(object);
    }
}

extern "C" bool fn_020ba1e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020ba1ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020ba1f8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020ba204(void* p) { return false; }

extern "C" bool fn_020ba20c(void* p) { return false; }

extern "C" bool fn_020ba214(void* p) { return true; }

extern "C" bool fn_020ba21c(void* p) { return false; }

extern "C" bool fn_020ba224(void* p) { return true; }

extern "C" void* fn_020ba230(void*, void*) { return 0; }

extern "C" int fn_020ba238(const void*) { return 0; }

extern "C" bool fn_020ba240(void* p) { return true; }

extern "C" void* fn_020ba248(const void*) { return 0; }

extern "C" bool fn_020ba250(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020ba264(void*) {}

extern "C" void* fn_020ba268(const void*, unsigned int) { return 0; }

extern "C" bool fn_020ba270(void*, const void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_020ba27c(void* storage) {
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

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104872e8, data_104872ec, data_10015874, Token,
                            data_10485ed4, data_10486d3c, data_1001580c, Token, data_10485ed0,
                            data_10486d38, data_100157fc);

extern "C" bool fn_020ba380(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void* fn_020ba43c(void* p) { return (char*)p + 16; }
