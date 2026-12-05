#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c94aec(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c94b40(const unsigned char*) { return false; }

extern "C" void fn_02c94b48(void*) {}

extern "C" bool fn_02c95660(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c9566c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c95678(void* p) { return false; }

extern "C" bool fn_02c95680(void* p) { return false; }

extern "C" bool fn_02c95688(void* p) { return true; }

extern "C" bool fn_02c95690(void* p) { return true; }

extern "C" bool fn_02c95698(void* p) { return false; }

extern "C" bool fn_02c956a0(void* p) { return false; }

extern "C" bool fn_02c956a8(void* p) { return true; }

extern "C" void* fn_02c956b4(void*, void*) { return 0; }

extern "C" int fn_02c956bc(const void*) { return 0; }

extern "C" bool fn_02c956c4(void* p) { return true; }

extern "C" void* fn_02c956cc(const void*) { return 0; }

extern "C" bool fn_02c956d4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c956e8(void*) {}

extern "C" void* fn_02c956ec(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c956f4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff34, data_10490fd4, data_101d0080, Pointer,
                            data_1048999c, data_104899a0, data_101d0070, Pointer, data_10487130,
                            data_10487158, data_101d0060, Token, data_10485ed4, data_10486d3c,
                            data_101d0050, Token, data_10485ed0, data_10486d38, data_101d0040);

extern "C" bool fn_02c956fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
