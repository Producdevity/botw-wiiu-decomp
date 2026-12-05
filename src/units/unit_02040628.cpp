#include "botw/runtime_type_chain.h"

extern "C" void* fn_020404c4(void* p) { return static_cast<char*>(p) + 40; }

extern "C" void* fn_020404cc(void* p) { return static_cast<char*>(p) + 88; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486be4, data_10486bf4, data_10008008, Token,
                            data_10486b60, data_10486b9c, data_10007ff8, Token, data_104868a4,
                            data_10486b30, data_10007fe8);

extern "C" bool fn_0204069c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
