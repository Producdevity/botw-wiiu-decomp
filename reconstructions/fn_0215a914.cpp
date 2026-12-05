#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487e68, data_10487e6c, data_10030adc,
                            Token, data_10485ed4, data_10486d3c, data_10030acc,
                            Token, data_10485ed0, data_10486d38, data_10030abc);

extern "C" bool fn_0215a914(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
