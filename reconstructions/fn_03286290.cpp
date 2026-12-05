#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10492974, data_10492978, data_102a09e8,
                            Token, data_10485cd8, data_10485cdc, data_102a09d8,
                            Token, data_10485cd0, data_10485cd4, data_102a09c8);

extern "C" bool fn_03286290(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
