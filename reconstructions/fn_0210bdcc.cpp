#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104878d4, data_104878d8, data_10022e58,
                            Token, data_10485ed4, data_10486d3c, data_10022e48,
                            Token, data_10485ed0, data_10486d38, data_10022e38);

extern "C" bool fn_0210bdcc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
