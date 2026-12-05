#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_021f09f8(void* object, unsigned flags);

extern "C" void fn_021f1be8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_021f09f8, 0, 0>(object, release_flags);
}

extern "C" bool fn_021f22a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021f22b0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021f22bc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021f22c8(void* p) { return false; }

extern "C" bool fn_021f22d0(void* p) { return false; }

extern "C" bool fn_021f22d8(void* p) { return true; }

extern "C" bool fn_021f22e0(void* p) { return false; }

extern "C" bool fn_021f22e8(void* p) { return false; }

extern "C" bool fn_021f22f0(void* p) { return true; }

extern "C" void* fn_021f22fc(void*, void*) { return 0; }

extern "C" int fn_021f2304(const void*) { return 0; }

extern "C" bool fn_021f230c(void* p) { return true; }

extern "C" void* fn_021f2314(const void*) { return 0; }

extern "C" bool fn_021f231c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021f2330(void*) {}

extern "C" void* fn_021f2334(const void*, unsigned int) { return 0; }

extern "C" bool fn_021f233c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488954, data_10488950, data_1004e65c, Pointer,
                            data_1048894c, data_10488948, data_1004e64c, Pointer, data_10485ed4,
                            data_10486d3c, data_1004e63c, Pointer, data_10485ed0, data_10486d38,
                            data_1004e62c);

extern "C" bool fn_021f2344(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
