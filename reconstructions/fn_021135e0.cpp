#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487988, data_1048798c, data_100249b8,
                            Token, data_10485ed4, data_10486d3c, data_100249a8,
                            Token, data_10485ed0, data_10486d38, data_10024998);

extern "C" bool fn_021135e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
