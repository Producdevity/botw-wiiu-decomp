#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b1e4, data_1048b1e8, data_102880bc,
                            Token, data_10485ed8, data_10486e88, data_102880ac,
                            Token, data_10485ed0, data_10486d38, data_1028809c);

extern "C" bool fn_0315ab20(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
