#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490138, data_10492938, data_1029ba7c,
                            Token, data_10485ed4, data_10486d3c, data_1029ba6c,
                            Token, data_10485ed0, data_10486d38, data_1029ba5c);

extern "C" bool fn_0326e5a0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
