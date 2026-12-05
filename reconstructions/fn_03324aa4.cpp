#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10492e2c, data_10492e30, data_102b0600,
                            Token, data_10485cd8, data_10485cdc, data_102b05f0,
                            Token, data_10485cd0, data_10485cd4, data_102b05e0);

extern "C" bool fn_03324aa4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
