#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a2d0, data_1048a2d4, data_100949ac,
                            Token, data_10485ed4, data_10486d3c, data_1009499c,
                            Token, data_10485ed0, data_10486d38, data_1009498c);

extern "C" bool fn_023841b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
