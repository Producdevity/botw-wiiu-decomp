#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104867a4, data_10495ca0, data_103024b4,
                            Token, data_10486550, data_104927ec, data_103024a4,
                            Token, data_10486548, data_104927e4, data_10302494);

extern "C" bool fn_03670a18(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
