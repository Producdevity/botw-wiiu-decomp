#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048aa84, data_1048aa88, data_100acd5c,
                            Token, data_10485ed4, data_10486d3c, data_100acd4c,
                            Token, data_10485ed0, data_10486d38, data_100acd3c);

extern "C" bool fn_0240f1a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
