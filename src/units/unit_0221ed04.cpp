#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0221dd08(void* object, unsigned flags);

extern "C" void fn_0221e7f8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0221dd08, 0, 0>(object, release_flags);
}

extern "C" bool fn_0221ed58(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0221ed64(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0221ed70(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0221ed7c(void* p) { return false; }

extern "C" bool fn_0221ed84(void* p) { return false; }

extern "C" bool fn_0221ed8c(void* p) { return true; }

extern "C" bool fn_0221ed94(void* p) { return false; }

extern "C" bool fn_0221ed9c(void* p) { return false; }

extern "C" bool fn_0221eda4(void* p) { return true; }

extern "C" void* fn_0221edb0(void*, void*) { return 0; }

extern "C" int fn_0221edb8(const void*) { return 0; }

extern "C" bool fn_0221edc0(void* p) { return true; }

extern "C" void* fn_0221edc8(const void*) { return 0; }

extern "C" bool fn_0221edd0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0221ede4(void*) {}

extern "C" void* fn_0221ede8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0221edf0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488db8, data_10488db4, data_100592dc, Pointer,
                            data_10488db0, data_10488dac, data_100592cc, Pointer, data_10485ed4,
                            data_10486d3c, data_100592bc, Pointer, data_10485ed0, data_10486d38,
                            data_100592ac);

extern "C" bool fn_0221edf8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
