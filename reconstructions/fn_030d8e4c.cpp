#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104863f0, data_1049133c, data_1027c7e0,
                            Token, data_10486218, data_1048b624, data_1027c7d0,
                            Token, data_10486204, data_1048b620, data_1027c7c0);

extern "C" bool fn_030d8e4c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
