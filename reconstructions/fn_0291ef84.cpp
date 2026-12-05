#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048de70, data_1048de6c, data_101658bc,
                            Token, data_10485ed8, data_10486e88, data_101658ac,
                            Token, data_10485ed0, data_10486d38, data_1016589c);

extern "C" bool fn_0291ef84(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
