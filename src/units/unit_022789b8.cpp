#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_0226c824(void*, void*);

extern "C" void fn_0308e6d0(void*);

extern "C" s32 data_1006a0a4;

namespace {
struct Layout {
    char padding_0[0x10];
    s32* vtable;
};
} // namespace

extern "C" void fn_022785c8(void* object, s32 flags) {
    if (object != 0) {
        ((Layout*)object)->vtable = &data_1006a0a4;
        fn_0226c824(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_02278be8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02278c2c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02278c70(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02278c7c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02278c88(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02278c94(void* p) { return false; }

extern "C" bool fn_02278c9c(void* p) { return false; }

extern "C" bool fn_02278ca4(void* p) { return true; }

extern "C" bool fn_02278cac(void* p) { return false; }

extern "C" bool fn_02278cb4(void* p) { return false; }

extern "C" bool fn_02278cbc(void* p) { return true; }

extern "C" void* fn_02278cc8(void*, void*) { return 0; }

extern "C" int fn_02278cd0(const void*) { return 0; }

extern "C" bool fn_02278cd8(void* p) { return true; }

extern "C" void* fn_02278ce0(const void*) { return 0; }

extern "C" bool fn_02278ce8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02278cfc(void*) {}

extern "C" void* fn_02278d00(const void*, unsigned int) { return 0; }

extern "C" bool fn_02279028(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489368, data_10489364, data_1006a068, Pointer,
                            data_1048926c, data_10489270, data_1006a058, Pointer, data_10485ed4,
                            data_10486d3c, data_1006a048, Pointer, data_10485ed0, data_10486d38,
                            data_1006a038);

extern "C" bool fn_02279030(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
