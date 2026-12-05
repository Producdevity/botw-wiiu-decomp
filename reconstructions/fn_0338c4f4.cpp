#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486b10, data_10486b0c, data_102b71a0,
                            Token, data_10485cd8, data_10485cdc, data_102b7190,
                            Token, data_10485cd0, data_10485cd4, data_102b70a0);

extern "C" bool fn_0338c4f4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
