#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10493fe0, data_10493fe4, data_102e23d0,
                            Token, data_10485cd8, data_10485cdc, data_102e23c0,
                            Token, data_10485cd0, data_10485cd4, data_102e23b0);

extern "C" bool fn_0355b8b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
