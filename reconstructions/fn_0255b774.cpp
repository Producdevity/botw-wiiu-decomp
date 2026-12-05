#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b928, data_1048b92c, data_100dec58,
                            Token, data_10485ed8, data_10486e88, data_100dec48,
                            Token, data_10485ed0, data_10486d38, data_100dec38);

extern "C" bool fn_0255b774(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
