#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fe08, data_10494050, data_102d1fe0,
                            Token, data_10485ed4, data_10486d3c, data_102d1fd0,
                            Token, data_10485ed0, data_10486d38, data_102d1fc0);

extern "C" bool fn_03503834(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
