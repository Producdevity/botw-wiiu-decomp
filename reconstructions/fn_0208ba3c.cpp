#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104870f4, data_104870f0, data_10010d2c,
                            Token, data_10485ed4, data_10486d3c, data_10010d0c,
                            Token, data_10485ed0, data_10486d38, data_10010cfc);

extern "C" bool fn_0208ba3c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
