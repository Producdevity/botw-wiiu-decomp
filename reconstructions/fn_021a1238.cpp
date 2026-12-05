#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488328, data_1048832c, data_1003d264,
                            Token, data_10485ed4, data_10486d3c, data_1003d1ec,
                            Token, data_10485ed0, data_10486d38, data_1003d1dc);

extern "C" bool fn_021a1238(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
