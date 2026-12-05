#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_021d81a8(void* object, unsigned flags);

extern "C" void fn_021d6ba8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_021d81a8, 0, 0>(object, release_flags);
}

extern "C" bool fn_021d7250(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d725c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021d7268(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d7274(void* p) { return false; }

extern "C" bool fn_021d727c(void* p) { return false; }

extern "C" bool fn_021d7284(void* p) { return true; }

extern "C" bool fn_021d728c(void* p) { return false; }

extern "C" bool fn_021d7294(void* p) { return false; }

extern "C" bool fn_021d729c(void* p) { return true; }

extern "C" void* fn_021d72a8(void*, void*) { return 0; }

extern "C" int fn_021d72b0(const void*) { return 0; }

extern "C" bool fn_021d72b8(void* p) { return true; }

extern "C" void* fn_021d72c0(const void*) { return 0; }

extern "C" bool fn_021d72c8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021d72dc(void*) {}

extern "C" void* fn_021d72e0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021d72e8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048869c, data_104886a0, data_100478b8, Pointer,
                            data_10488680, data_1048867c, data_100478a8, Pointer, data_10485ed4,
                            data_10486d3c, data_10047898, Pointer, data_10485ed0, data_10486d38,
                            data_10047888);

extern "C" bool fn_021d72f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
