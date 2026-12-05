#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048775c, data_10487758, data_10074740,
                            Token, data_10485ed4, data_10486d3c, data_10074730,
                            Token, data_10485ed0, data_10486d38, data_10074720);

extern "C" bool fn_022c1920(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
