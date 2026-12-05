#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02b8f4ac(void* p) { *((unsigned char*)p + 0) = 0; }

extern "C" bool fn_02b8fdb8(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)p & bits) != 0;
}

extern "C" void fn_02b8fdd0(void* p, unsigned char mask) { *((unsigned char*)p + 0) &= ~mask; }

namespace {
struct InferredObject {
    unsigned char value;
};
} // namespace

extern "C" void fn_02b900e4(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned char>(object->value | bits);
}

extern "C" bool fn_02b901f4(void* p) { return false; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

extern "C" unsigned char data_101b2958[];

extern "C" void fn_02b904fc(void* self, int flags) {
    unsigned char* vtable = data_101b2958;
    if (self != 0) {
        *(unsigned char**)((char*)self + 20) = vtable;
        fn_030eb73c((char*)self + 4, 2);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" bool fn_02b9055c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02b90568(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02b90574(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02b90580(void* p) { return false; }

extern "C" bool fn_02b90588(void* p) { return false; }

extern "C" bool fn_02b90590(void* p) { return true; }

extern "C" bool fn_02b90598(void* p) { return false; }

extern "C" bool fn_02b905a0(void* p) { return false; }

extern "C" bool fn_02b905a8(void* p) { return true; }

extern "C" void* fn_02b905b4(void*, void*) { return 0; }

extern "C" int fn_02b905bc(const void*) { return 0; }

extern "C" bool fn_02b905c4(void* p) { return true; }

extern "C" void* fn_02b905cc(const void*) { return 0; }

extern "C" bool fn_02b905d4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02b905e8(void*) {}

extern "C" void* fn_02b905ec(const void*, unsigned int) { return 0; }

extern "C" bool fn_02b905f4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fbdc, data_10490534, data_101b27b8, Token,
                            data_10485ed4, data_10486d3c, data_101b27a8, Token, data_10485ed0,
                            data_10486d38, data_101b2798);

extern "C" bool fn_02b905fc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
