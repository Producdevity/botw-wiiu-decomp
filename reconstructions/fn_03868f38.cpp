#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487400, data_10496678, data_10328e28,
                            Token, data_104873f8, data_10495dd4, data_10328e18,
                            Token, data_10486300, data_10495dac, data_10328e08);

extern "C" bool fn_03868f38(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
