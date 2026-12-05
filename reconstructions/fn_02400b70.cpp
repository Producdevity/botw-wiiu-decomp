#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a9a0, data_1048a9a4, data_100aa348,
                            Token, data_10485ed4, data_10486d3c, data_100aa338,
                            Token, data_10485ed0, data_10486d38, data_100aa328);

extern "C" bool fn_02400b70(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
