#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022ebfe0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" int fn_022ec034(char** self) {
    *(unsigned*)(*self + 868) |= 0x2000;
    return 1;
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022ec7b4(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_022ec7e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022ec7ec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022ec7f8(void* p) { return false; }

extern "C" bool fn_022ec800(void* p) { return false; }

extern "C" bool fn_022ec808(void* p) { return true; }

extern "C" bool fn_022ec810(void* p) { return false; }

extern "C" bool fn_022ec818(void* p) { return false; }

extern "C" bool fn_022ec820(void* p) { return true; }

extern "C" void* fn_022ec82c(void*, void*) { return 0; }

extern "C" int fn_022ec834(const void*) { return 0; }

extern "C" bool fn_022ec83c(void* p) { return true; }

extern "C" void* fn_022ec844(const void*) { return 0; }

extern "C" bool fn_022ec84c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022ec860(void*) {}

extern "C" void* fn_022ec864(const void*, unsigned int) { return 0; }

extern "C" bool fn_022ec86c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104899e8, data_104899e4, data_1007ab94, Token,
                            data_10485ed4, data_10486d3c, data_1007ab84, Token, data_10485ed0,
                            data_10486d38, data_1007ab74);

extern "C" bool fn_022ec874(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
