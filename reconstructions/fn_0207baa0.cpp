#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486f68, data_10486f6c, data_1000ded0,
                            Token, data_10485ed4, data_10486d3c, data_1000dec0,
                            Token, data_10485ed0, data_10486d38, data_1000deb0);

extern "C" bool fn_0207baa0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
