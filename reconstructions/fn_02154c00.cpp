#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487df8, data_10487dfc, data_1002f840,
                            Token, data_10485ed4, data_10486d3c, data_1002f830,
                            Token, data_10485ed0, data_10486d38, data_1002f820);

extern "C" bool fn_02154c00(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
