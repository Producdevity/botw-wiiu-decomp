#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104872d0, data_104872cc, data_10015ab0,
                            Token, data_10485ed4, data_10486d3c, data_10015aa0,
                            Token, data_10485ed0, data_10486d38, data_10015a90);

extern "C" bool fn_020bbdb0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
