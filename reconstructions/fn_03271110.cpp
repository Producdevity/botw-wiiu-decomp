#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10492944, data_10492948, data_1029c1a0,
                            Token, data_10485cd8, data_10485cdc, data_1029c190,
                            Token, data_10485cd0, data_10485cd4, data_1029c180);

extern "C" bool fn_03271110(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
