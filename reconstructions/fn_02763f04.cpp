#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048cc50, data_1048cc54, data_101278f4,
                            Token, data_10485ed8, data_10486e88, data_101278e4,
                            Token, data_10485ed0, data_10486d38, data_101278d4);

extern "C" bool fn_02763f04(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
