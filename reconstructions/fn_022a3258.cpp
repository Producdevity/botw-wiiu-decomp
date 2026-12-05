#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489620, data_10489624, data_10070ca0,
                            Token, data_10485ed4, data_10486d3c, data_10070c90,
                            Token, data_10485ed0, data_10486d38, data_10070c80);

extern "C" bool fn_022a3258(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
