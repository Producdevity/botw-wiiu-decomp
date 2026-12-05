#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0215c38c(void* object, unsigned flags);

extern "C" void fn_0244e0cc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0215c38c, 0, 0>(object, release_flags);
}

extern "C" bool fn_0244e6e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0244e6ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0244e6f8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0244e704(void* p) { return false; }

extern "C" bool fn_0244e70c(void* p) { return false; }

extern "C" bool fn_0244e714(void* p) { return true; }

extern "C" bool fn_0244e71c(void* p) { return false; }

extern "C" bool fn_0244e724(void* p) { return false; }

extern "C" bool fn_0244e72c(void* p) { return true; }

extern "C" void* fn_0244e738(void*, void*) { return 0; }

extern "C" int fn_0244e740(const void*) { return 0; }

extern "C" bool fn_0244e748(void* p) { return true; }

extern "C" void* fn_0244e750(const void*) { return 0; }

extern "C" bool fn_0244e758(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0244e76c(void*) {}

extern "C" void* fn_0244e770(const void*, unsigned int) { return 0; }

extern "C" bool fn_0244e928(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048ae9c, data_1048aea0, data_100b8df8, Pointer,
                            data_10487e98, data_10487e9c, data_100b8de8, Pointer, data_10485ed4,
                            data_10486d3c, data_100b8dd8, Pointer, data_10485ed0, data_10486d38,
                            data_100b8dc8);

extern "C" bool fn_0244e930(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
