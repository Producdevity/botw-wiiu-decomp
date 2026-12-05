#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b084, data_1048b080, data_100be814,
                            Token, data_10485ed4, data_10486d3c, data_100be804,
                            Token, data_10485ed0, data_10486d38, data_100be7f4);

extern "C" bool fn_0246fe24(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
