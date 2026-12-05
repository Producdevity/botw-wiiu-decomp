#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048e1a0, data_1048e1a4, data_1016f2dc,
                            Token, data_10485ed8, data_10486e88, data_1016f2cc,
                            Token, data_10485ed0, data_10486d38, data_1016f2bc);

extern "C" bool fn_029660e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
