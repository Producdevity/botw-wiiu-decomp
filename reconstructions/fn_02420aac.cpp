#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048abc4, data_1048abc8, data_100b05fc,
                            Token, data_10485ed4, data_10486d3c, data_100b05d4,
                            Token, data_10485ed0, data_10486d38, data_100b05c4);

extern "C" bool fn_02420aac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
