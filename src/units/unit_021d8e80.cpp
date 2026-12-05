#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_021d89a8(int a0, int a1) {}

extern "C" void fn_021d81a8(void* object, unsigned flags);

extern "C" void fn_021d8a94(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_021d81a8, 0, 0>(object, release_flags);
}

extern "C" bool fn_021d8ed4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d8ee0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021d8eec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d8ef8(void* p) { return false; }

extern "C" bool fn_021d8f00(void* p) { return false; }

extern "C" bool fn_021d8f08(void* p) { return true; }

extern "C" bool fn_021d8f10(void* p) { return false; }

extern "C" bool fn_021d8f18(void* p) { return false; }

extern "C" bool fn_021d8f20(void* p) { return true; }

extern "C" void* fn_021d8f2c(void*, void*) { return 0; }

extern "C" int fn_021d8f34(const void*) { return 0; }

extern "C" bool fn_021d8f3c(void* p) { return true; }

extern "C" void* fn_021d8f44(const void*) { return 0; }

extern "C" bool fn_021d8f4c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021d8f60(void*) {}

extern "C" void* fn_021d8f64(const void*, unsigned int) { return 0; }

extern "C" bool fn_021d8f6c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104886c4, data_104886c8, data_100482cc, Pointer,
                            data_10488680, data_1048867c, data_100482bc, Pointer, data_10485ed4,
                            data_10486d3c, data_100482ac, Pointer, data_10485ed0, data_10486d38,
                            data_1004829c);

extern "C" bool fn_021d8f7c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
