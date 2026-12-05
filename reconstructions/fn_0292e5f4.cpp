#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048df6c, data_1048df70, data_10168bc8,
                            Token, data_10485ed8, data_10486e88, data_10168bb8,
                            Token, data_10485ed0, data_10486d38, data_10168ba8);

extern "C" bool fn_0292e5f4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
