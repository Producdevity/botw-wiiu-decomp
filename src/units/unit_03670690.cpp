#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_036706d0(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104867a0, data_10495c9c, data_103024b4, Token,
                            data_10486550, data_104927ec, data_103024a4, Token, data_10486548,
                            data_104927e4, data_10302494);

extern "C" bool fn_0367094c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
