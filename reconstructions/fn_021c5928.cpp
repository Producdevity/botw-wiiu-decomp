#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104885a0, data_104885a4, data_10043dfc,
                            Token, data_10485ed4, data_10486d3c, data_10043dec,
                            Token, data_10485ed0, data_10486d38, data_10043ddc);

extern "C" bool fn_021c5928(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
