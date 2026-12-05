#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b08c, data_1048b088, data_100be98c,
                            Token, data_10485ed4, data_10486d3c, data_100be97c,
                            Token, data_10485ed0, data_10486d38, data_100be96c);

extern "C" bool fn_02473a50(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
