#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02363080(void* object, unsigned flags);

extern "C" void fn_0208fd8c(void* object, unsigned flags) {
    teardown::destroy<fn_02363080, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_023630e8(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10011628;

extern "C" void fn_0208feb4(void* object) {
    struct Pair {
        const void* data;
        const void* shared;
    } pair;

    fn_023630e8(object);
    pair.shared = &data_10263910;
    pair.data = &data_10011628;
    fn_030e9be0(object, (char*)object + 0x14, &pair.data);
}

extern "C" bool fn_02090130(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0209013c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02090148(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02090154(void* p) { return false; }

extern "C" bool fn_0209015c(void* p) { return false; }

extern "C" bool fn_02090164(void* p) { return true; }

extern "C" bool fn_0209016c(void* p) { return false; }

extern "C" bool fn_02090174(void* p) { return false; }

extern "C" bool fn_0209017c(void* p) { return true; }

extern "C" void* fn_02090188(void*, void*) { return 0; }

extern "C" int fn_02090190(const void*) { return 0; }

extern "C" bool fn_02090198(void* p) { return true; }

extern "C" void* fn_020901a0(const void*) { return 0; }

extern "C" bool fn_020901a8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020901bc(void*) {}

extern "C" void* fn_020901c0(const void*, unsigned int) { return 0; }

extern "C" bool fn_020901c8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048714c, data_10487150, data_1001160c, Pointer,
                            data_10487144, data_10487148, data_100115fc, Pointer, data_10485ed4,
                            data_10486d3c, data_100115ec, Pointer, data_10485ed0, data_10486d38,
                            data_100115dc);

extern "C" bool fn_020901d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
