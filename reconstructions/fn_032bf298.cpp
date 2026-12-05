#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fcec, data_10492cc8, data_102a6da0,
                            Token, data_10485ed4, data_10486d3c, data_102a6d90,
                            Token, data_10485ed0, data_10486d38, data_102a6d80);

extern "C" bool fn_032bf298(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
