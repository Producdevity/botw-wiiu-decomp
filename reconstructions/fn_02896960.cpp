#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048d958, data_1048d95c, data_10150b3c,
                            Token, data_10485ed8, data_10486e88, data_10150b2c,
                            Token, data_10485ed0, data_10486d38, data_10150b1c);

extern "C" bool fn_02896960(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
