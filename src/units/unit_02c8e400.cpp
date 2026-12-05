#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c8db50(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c8dba4(void* p) { return true; }

extern "C" void fn_021fcdc4(void* object, unsigned flags);

extern "C" void fn_02c8dd6c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_021fcdc4, 0, 0>(object, release_flags);
}

extern "C" void fn_02c8e628(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02c8e63c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02c8e650(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c8e65c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c8e668(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02c8e674(void* p) { return false; }

extern "C" bool fn_02c8e67c(void* p) { return false; }

extern "C" bool fn_02c8e684(void* p) { return true; }

extern "C" bool fn_02c8e68c(void* p) { return false; }

extern "C" bool fn_02c8e694(void* p) { return false; }

extern "C" bool fn_02c8e69c(void* p) { return true; }

extern "C" void* fn_02c8e6a8(void*, void*) { return 0; }

extern "C" int fn_02c8e6b0(const void*) { return 0; }

extern "C" bool fn_02c8e6b8(void* p) { return true; }

extern "C" void* fn_02c8e6c0(const void*) { return 0; }

extern "C" bool fn_02c8e6c8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c8e6dc(void*) {}

extern "C" void* fn_02c8e6e0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c8e6e8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff04, data_10490fa4, data_101cec94, Pointer,
                            data_10488a3c, data_10488a40, data_101cec84, Pointer, data_10488a34,
                            data_10488a38, data_101cec74, Token, data_10485ed4, data_10486d3c,
                            data_101cec64, Token, data_10485ed0, data_10486d38, data_101cec54);

extern "C" bool fn_02c8e6f0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
