#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048cb3c, data_1048cb40, data_10123a00,
                            Token, data_10485ed8, data_10486e88, data_101239f0,
                            Token, data_10485ed0, data_10486d38, data_101239e0);

extern "C" bool fn_0274d4d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
