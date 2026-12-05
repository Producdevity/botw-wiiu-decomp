#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104863f8, data_1049250c, data_1027c768,
                            Token, data_10486218, data_1048b624, data_1027c758,
                            Token, data_10486204, data_1048b620, data_1027c748);

extern "C" bool fn_030d880c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
