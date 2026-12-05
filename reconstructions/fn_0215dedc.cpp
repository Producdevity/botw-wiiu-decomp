#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487ea4, data_10487ea0, data_10031314,
                            Token, data_10485ed4, data_10486d3c, data_10031304,
                            Token, data_10485ed0, data_10486d38, data_100312f4);

extern "C" bool fn_0215dedc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
