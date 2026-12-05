#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048bd38, data_1048bd34, data_100ec4c4,
                            Token, data_10485ed8, data_10486e88, data_100ec48c,
                            Token, data_10485ed0, data_10486d38, data_100ec47c);

extern "C" bool fn_025b89a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
