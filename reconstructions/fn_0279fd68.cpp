#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048ce40, data_1048ce44, data_1012ea78,
                            Token, data_10485ed8, data_10486e88, data_1012ea68,
                            Token, data_10485ed0, data_10486d38, data_1012ea58);

extern "C" bool fn_0279fd68(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
