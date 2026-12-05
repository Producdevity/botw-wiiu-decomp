#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c6fd8c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02c6fde0(void* p) { return *((unsigned char*)p + 16); }

extern "C" bool fn_02c71bdc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c71be8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c71bf4(void* p) { return false; }

extern "C" bool fn_02c71bfc(void* p) { return false; }

extern "C" bool fn_02c71c04(void* p) { return true; }

extern "C" bool fn_02c71c0c(void* p) { return true; }

extern "C" bool fn_02c71c14(void* p) { return false; }

extern "C" bool fn_02c71c1c(void* p) { return false; }

extern "C" bool fn_02c71c24(void* p) { return true; }

extern "C" void* fn_02c71c30(void*, void*) { return 0; }

extern "C" int fn_02c71c38(const void*) { return 0; }

extern "C" bool fn_02c71c40(void* p) { return true; }

extern "C" void* fn_02c71c48(const void*) { return 0; }

extern "C" bool fn_02c71c50(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c71c64(void*) {}

extern "C" void* fn_02c71c68(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c71c70(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fe9c, data_10490f10, data_101ca9e8, Pointer,
                            data_1048999c, data_104899a0, data_101ca9d8, Pointer, data_10487130,
                            data_10487158, data_101ca998, Token, data_10485ed4, data_10486d3c,
                            data_101ca988, Token, data_10485ed0, data_10486d38, data_101ca978);

extern "C" bool fn_02c71c88(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
