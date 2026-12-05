#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_021070c4(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10021f5c;

extern "C" void fn_021069c4(void* object) {
    struct Pair {
        const void* data;
        const void* shared;
    } pair;

    fn_021070c4(object);
    pair.shared = &data_10263910;
    pair.data = &data_10021f5c;
    fn_030e9b44(object, (char*)object + 0x14, &pair.data);
}

extern "C" bool fn_02106d58(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02106d64(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02106d70(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02106d7c(void* p) { return false; }

extern "C" bool fn_02106d84(void* p) { return false; }

extern "C" bool fn_02106d8c(void* p) { return true; }

extern "C" bool fn_02106d94(void* p) { return false; }

extern "C" bool fn_02106d9c(void* p) { return false; }

extern "C" bool fn_02106da4(void* p) { return true; }

extern "C" void* fn_02106db0(void*, void*) { return 0; }

extern "C" int fn_02106db8(const void*) { return 0; }

extern "C" bool fn_02106dc0(void* p) { return true; }

extern "C" void* fn_02106dc8(const void*) { return 0; }

extern "C" bool fn_02106dd0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02106de4(void*) {}

extern "C" void* fn_02106de8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02106df0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048788c, data_10487890, data_10021f48, Pointer,
                            data_10487874, data_10487878, data_10021ef8, Pointer, data_10485ed4,
                            data_10486d3c, data_10021ee8, Pointer, data_10485ed0, data_10486d38,
                            data_10021ed8);

extern "C" bool fn_02106e00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
