#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b3b8, data_1048b3bc, data_100dd258,
                            Token, data_10485ed8, data_10486e88, data_100dd248,
                            Token, data_10485ed0, data_10486d38, data_100dd1d0);

extern "C" bool fn_02551c60(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
