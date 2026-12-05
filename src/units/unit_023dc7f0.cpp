#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023dc48c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023dc4e0(void*, void*) { return true; }

extern "C" bool fn_023dca18(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023dca24(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023dca30(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023dca3c(void*) { return false; }

extern "C" bool fn_023dca44(void*) { return false; }

extern "C" bool fn_023dca4c(void* p) { return true; }

extern "C" bool fn_023dca54(void* p) { return false; }

extern "C" bool fn_023dca5c(void* p) { return false; }

extern "C" bool fn_023dca64(void*) { return true; }

extern "C" void fn_023dca6c(void*) {}

extern "C" void* fn_023dca70(void*, void*) { return 0; }

extern "C" int fn_023dca78(const void*) { return 0; }

extern "C" bool fn_023dca80(void*, void*, void*) { return true; }

extern "C" void* fn_023dca88(const void*) { return 0; }

extern "C" bool fn_023dca90(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023dcaa4(void*) {}

extern "C" void* fn_023dcaa8(const void*, unsigned int) { return 0; }

extern "C" bool fn_023dcab0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a7d8, data_1048a7dc, data_100a4d24, Pointer,
                            data_10487388, data_10487384, data_100a4d14, Pointer, data_10487130,
                            data_10487158, data_100a4d04, Token, data_10485ed4, data_10486d3c,
                            data_100a4cf4, Token, data_10485ed0, data_10486d38, data_100a4ce4);

extern "C" bool fn_023dcab8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
