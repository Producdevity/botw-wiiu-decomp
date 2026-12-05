#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488508, data_1048850c, data_1004256c,
                            Token, data_10485ed4, data_10486d3c, data_1004255c,
                            Token, data_10485ed0, data_10486d38, data_1004254c);

extern "C" bool fn_021bd234(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
