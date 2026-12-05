#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489c70, data_10489c74, data_10081908,
                            Token, data_10485ed4, data_10486d3c, data_100818c8,
                            Token, data_10485ed0, data_10486d38, data_100818b8);

extern "C" bool fn_0230cf8c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
