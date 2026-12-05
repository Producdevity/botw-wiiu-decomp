#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487064, data_10487068, data_1000f744,
                            Token, data_10485ed4, data_10486d3c, data_1000f734,
                            Token, data_10485ed0, data_10486d38, data_1000f724);

extern "C" bool fn_02083ac8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
