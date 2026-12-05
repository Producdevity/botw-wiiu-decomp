#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488540, data_10488544, data_10042e6c,
                            Token, data_10485ed4, data_10486d3c, data_10042e5c,
                            Token, data_10485ed0, data_10486d38, data_10042e4c);

extern "C" bool fn_021c0140(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
