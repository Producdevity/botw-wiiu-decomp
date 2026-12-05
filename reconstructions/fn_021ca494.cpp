#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104885d8, data_104885dc, data_10044d40,
                            Token, data_10485ed4, data_10486d3c, data_10044d30,
                            Token, data_10485ed0, data_10486d38, data_10044d20);

extern "C" bool fn_021ca494(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
