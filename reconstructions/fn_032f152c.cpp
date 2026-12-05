#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048688c, data_104868f0, data_102ab6c0,
                            Token, data_10485cd8, data_10485cdc, data_102ab6b0,
                            Token, data_10485cd0, data_10485cd4, data_102ab5d0);

extern "C" bool fn_032f152c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
