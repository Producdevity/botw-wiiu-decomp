#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487efc, data_10487ef8, data_10032218,
                            Token, data_10485ed4, data_10486d3c, data_10032208,
                            Token, data_10485ed0, data_10486d38, data_100321f8);

extern "C" bool fn_02161aa4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
