#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b288, data_1048b284, data_100e82a0,
                            Token, data_10485ed8, data_10486e88, data_100e8290,
                            Token, data_10485ed0, data_10486d38, data_100e8280);

extern "C" bool fn_02598014(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
