#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048af0c, data_1048af10, data_100ba474,
                            Token, data_10485ed4, data_10486d3c, data_100ba464,
                            Token, data_10485ed0, data_10486d38, data_100ba454);

extern "C" bool fn_024593d4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
