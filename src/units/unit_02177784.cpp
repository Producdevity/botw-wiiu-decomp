#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

typedef unsigned int u32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

extern "C" s32 data_10036318;

namespace {
struct PairedBufferOwner {
    char unknown_0[4];
    char base[8];
    s32* vtable;
    char unknown_10[0x50];
    void* first;
    void* second;
};
} // namespace

extern "C" void fn_02175efc(void* object, u32 flags) {
    if (object != 0) {
        void* first = static_cast<PairedBufferOwner*>(object)->first;
        static_cast<PairedBufferOwner*>(object)->vtable = &data_10036318;
        if (first != 0) {
            fn_0308e6d0(first);
            static_cast<PairedBufferOwner*>(object)->first = 0;
        }
        void* second = static_cast<PairedBufferOwner*>(object)->second;
        if (second != 0) {
            fn_0308e6d0(second);
            static_cast<PairedBufferOwner*>(object)->second = 0;
        }
        fn_030eb73c(static_cast<PairedBufferOwner*>(object)->base, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_02177818(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02177824(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02177830(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0217783c(void* p) { return false; }

extern "C" bool fn_02177844(void* p) { return false; }

extern "C" bool fn_0217784c(void* p) { return true; }

extern "C" bool fn_02177854(void* p) { return false; }

extern "C" bool fn_0217785c(void* p) { return false; }

extern "C" bool fn_02177864(void* p) { return true; }

extern "C" void* fn_02177870(void*, void*) { return 0; }

extern "C" int fn_02177878(const void*) { return 0; }

extern "C" bool fn_02177880(void* p) { return true; }

extern "C" void* fn_02177888(const void*) { return 0; }

extern "C" bool fn_02177890(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021778a4(void*) {}

extern "C" void* fn_021778a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021778b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487eb8, data_10487ebc, data_10036178, Token,
                            data_10485ed4, data_10486d3c, data_10036168, Token, data_10485ed0,
                            data_10486d38, data_10036158);

extern "C" bool fn_021778b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
