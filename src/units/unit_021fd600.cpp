#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021fd2dc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021fd330(void* p) { return true; }

// Observed behavior: set bit 2 in byte at offset 11. Original types and names are unknown.
extern "C" void fn_021fd338(unsigned char* object) { object[11] |= 4; }

extern "C" void fn_021fd348() {}

extern "C" bool fn_021fd828(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021fd834(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021fd840(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021fd84c(void* p) { return false; }

extern "C" bool fn_021fd854(void* p) { return false; }

extern "C" bool fn_021fd85c(void* p) { return true; }

extern "C" bool fn_021fd864(void* p) { return false; }

extern "C" bool fn_021fd86c(void* p) { return false; }

extern "C" bool fn_021fd874(void* p) { return true; }

extern "C" void* fn_021fd880(void*, void*) { return 0; }

extern "C" int fn_021fd888(const void*) { return 0; }

extern "C" bool fn_021fd890(void* p) { return true; }

extern "C" void* fn_021fd898(const void*) { return 0; }

extern "C" bool fn_021fd8a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021fd8b4(void*) {}

extern "C" void* fn_021fd8b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021fd8c0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488a34, data_10488a38, data_10050c20, Token,
                            data_10485ed4, data_10486d3c, data_10050c10, Token, data_10485ed0,
                            data_10486d38, data_10050c00);

extern "C" bool fn_021fd8c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
