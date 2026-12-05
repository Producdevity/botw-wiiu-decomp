#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489cf8, data_10489cfc, data_10083040,
                            Token, data_10485ed4, data_10486d3c, data_10083030,
                            Token, data_10485ed0, data_10486d38, data_10083020);

extern "C" bool fn_02314e34(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
