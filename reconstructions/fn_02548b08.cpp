#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b85c, data_1048b858, data_100db784,
                            Token, data_10485ed8, data_10486e88, data_100db774,
                            Token, data_10485ed0, data_10486d38, data_100db764);

extern "C" bool fn_02548b08(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
