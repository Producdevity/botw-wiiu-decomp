#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486348, data_104864bc, data_102ba8e8,
                            Token, data_10485cd8, data_10485cdc, data_102ba8c8,
                            Token, data_10485cd0, data_10485cd4, data_102ba850);

extern "C" bool fn_033bc67c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
