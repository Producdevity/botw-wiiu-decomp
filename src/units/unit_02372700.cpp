#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02372754(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02372798(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023727a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023727b0(void* p) { return false; }

extern "C" bool fn_023727b8(void* p) { return false; }

extern "C" bool fn_023727c0(void* p) { return true; }

extern "C" bool fn_023727c8(void* p) { return true; }

extern "C" bool fn_023727d0(void* p) { return false; }

extern "C" bool fn_023727d8(void* p) { return false; }

extern "C" bool fn_023727e0(void* p) { return true; }

extern "C" void* fn_023727ec(void*, void*) { return 0; }

extern "C" int fn_023727f4(const void*) { return 0; }

extern "C" bool fn_023727fc(void* p) { return true; }

extern "C" void* fn_02372804(const void*) { return 0; }

extern "C" bool fn_0237280c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02372820(void*) {}

extern "C" void* fn_02372824(const void*, unsigned int) { return 0; }

extern "C" bool fn_023729bc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a214, data_1048a210, data_10092414, Pointer,
                            data_10487130, data_10487158, data_10092404, Pointer, data_10485ed4,
                            data_10486d3c, data_100923f4, Pointer, data_10485ed0, data_10486d38,
                            data_100923e4);

extern "C" bool fn_023729c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
