#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104901e8, data_10491190, data_101de6ac,
                            Token, data_10485ed8, data_10486e88, data_101de69c,
                            Token, data_10485ed0, data_10486d38, data_101de68c);

extern "C" bool fn_02d00d50(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
