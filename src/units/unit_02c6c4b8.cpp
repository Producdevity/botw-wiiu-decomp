#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c6ade4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02c6ae38(void* p) { return *((unsigned char*)p + 16); }

extern "C" bool fn_02c6c6e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c6c6ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c6c6f8(void* p) { return false; }

extern "C" bool fn_02c6c700(void* p) { return false; }

extern "C" bool fn_02c6c708(void* p) { return true; }

extern "C" bool fn_02c6c710(void* p) { return true; }

extern "C" bool fn_02c6c718(void* p) { return false; }

extern "C" bool fn_02c6c720(void* p) { return false; }

extern "C" bool fn_02c6c728(void* p) { return true; }

extern "C" void* fn_02c6c734(void*, void*) { return 0; }

extern "C" int fn_02c6c73c(const void*) { return 0; }

extern "C" bool fn_02c6c744(void* p) { return true; }

extern "C" void* fn_02c6c74c(const void*) { return 0; }

extern "C" bool fn_02c6c754(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c6c768(void*) {}

extern "C" void* fn_02c6c76c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c6c774(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fe88, data_10490efc, data_101c9e58, Pointer,
                            data_1048999c, data_104899a0, data_101c9e48, Pointer, data_10487130,
                            data_10487158, data_101c9e08, Token, data_10485ed4, data_10486d3c,
                            data_101c9df8, Token, data_10485ed0, data_10486d38, data_101c9de8);

extern "C" bool fn_02c6c77c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
