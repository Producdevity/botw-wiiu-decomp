#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10495d0c, data_10496c40, data_1033f144,
                            Token, data_1048637c, data_10493bbc, data_1033f134,
                            Token, data_10485e28, data_10486b20, data_1033f114);

extern "C" bool fn_03944e24(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
