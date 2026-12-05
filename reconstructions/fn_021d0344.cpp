#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486f1c, data_10486f20, data_10045e20,
                            Token, data_10485ed4, data_10486d3c, data_10045de8,
                            Token, data_10485ed0, data_10486d38, data_10045dd8);

extern "C" bool fn_021d0344(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
