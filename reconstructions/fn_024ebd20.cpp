#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b40c, data_1048b408, data_100cd718,
                            Token, data_10485ed8, data_10486e88, data_100cd708,
                            Token, data_10485ed0, data_10486d38, data_100cd6f8);

extern "C" bool fn_024ebd20(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
