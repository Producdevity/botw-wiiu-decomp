#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b7f4, data_1048b7f8, data_100da748,
                            Token, data_10485ed8, data_10486e88, data_100da738,
                            Token, data_10485ed0, data_10486d38, data_100da728);

extern "C" bool fn_025423b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
