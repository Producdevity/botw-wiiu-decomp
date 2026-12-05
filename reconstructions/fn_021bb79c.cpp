#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104884e8, data_104884ec, data_10042034,
                            Token, data_10485ed4, data_10486d3c, data_10042024,
                            Token, data_10485ed0, data_10486d38, data_10042014);

extern "C" bool fn_021bb79c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
