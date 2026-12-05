#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104934e0, data_104934e4, data_102b56a8,
                            Token, data_10485cd8, data_10485cdc, data_102b5698,
                            Token, data_10485cd0, data_10485cd4, data_102b5688);

extern "C" bool fn_033699d0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
