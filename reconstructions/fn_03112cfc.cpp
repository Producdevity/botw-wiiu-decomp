#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fcfc, data_104925d0, data_1028129c,
                            Token, data_10485ed4, data_10486d3c, data_1028128c,
                            Token, data_10485ed0, data_10486d38, data_1028127c);

extern "C" bool fn_03112cfc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
