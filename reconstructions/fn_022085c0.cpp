#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488b04, data_10488b00, data_10053248,
                            Token, data_10485ed4, data_10486d3c, data_10053238,
                            Token, data_10485ed0, data_10486d38, data_10053228);

extern "C" bool fn_022085c0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
