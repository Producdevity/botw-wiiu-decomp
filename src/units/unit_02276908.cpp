#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_0226c824(void*, void*);

extern "C" void fn_0308e6d0(void*);

extern "C" s32 data_10069b98;

namespace {
struct Layout {
    char padding_0[0x10];
    s32* vtable;
};
} // namespace

extern "C" void fn_02275eec(void* object, s32 flags) {
    if (object != 0) {
        ((Layout*)object)->vtable = &data_10069b98;
        fn_0226c824(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_02276b38(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02276b7c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02276b88(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02276b94(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02276ba0(void* p) { return false; }

extern "C" bool fn_02276ba8(void* p) { return false; }

extern "C" bool fn_02276bb0(void* p) { return true; }

extern "C" bool fn_02276bb8(void* p) { return false; }

extern "C" bool fn_02276bc0(void* p) { return false; }

extern "C" bool fn_02276bc8(void* p) { return true; }

extern "C" void* fn_02276bd4(void*, void*) { return 0; }

extern "C" int fn_02276bdc(const void*) { return 0; }

extern "C" bool fn_02276be4(void* p) { return true; }

extern "C" void* fn_02276bec(const void*) { return 0; }

extern "C" bool fn_02276bf4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02276c08(void*) {}

extern "C" void* fn_02276c0c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02276da4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489348, data_10489344, data_10069b34, Pointer,
                            data_1048926c, data_10489270, data_10069b24, Pointer, data_10485ed4,
                            data_10486d3c, data_10069b14, Pointer, data_10485ed0, data_10486d38,
                            data_10069b04);

extern "C" bool fn_02276dac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
