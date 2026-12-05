#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048af38, data_1048af34, data_100bab1c,
                            Token, data_10485ed4, data_10486d3c, data_100bab0c,
                            Token, data_10485ed0, data_10486d38, data_100baafc);

extern "C" bool fn_0245c2e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
