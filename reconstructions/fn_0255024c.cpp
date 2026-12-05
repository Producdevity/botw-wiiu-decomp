#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b8c8, data_1048b8cc, data_100dd024,
                            Token, data_10485ed8, data_10486e88, data_100dd014,
                            Token, data_10485ed0, data_10486d38, data_100dd004);

extern "C" bool fn_0255024c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
