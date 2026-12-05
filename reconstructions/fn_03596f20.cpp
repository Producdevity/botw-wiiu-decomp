#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10494d80, data_10494d84, data_102e77ec,
                            Token, data_10485cd8, data_10485cdc, data_102e77dc,
                            Token, data_10485cd0, data_10485cd4, data_102e77cc);

extern "C" bool fn_03596f20(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
