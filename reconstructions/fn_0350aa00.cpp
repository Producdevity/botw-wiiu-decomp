#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490104, data_10494094, data_102d3360,
                            Token, data_10485ed4, data_10486d3c, data_102d3350,
                            Token, data_10485ed0, data_10486d38, data_102d3340);

extern "C" bool fn_0350aa00(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
