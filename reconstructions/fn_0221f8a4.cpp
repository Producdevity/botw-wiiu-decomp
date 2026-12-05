#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488dbc, data_10488dc0, data_10059458,
                            Token, data_10485ed4, data_10486d3c, data_10059448,
                            Token, data_10485ed0, data_10486d38, data_10059438);

extern "C" bool fn_0221f8a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
