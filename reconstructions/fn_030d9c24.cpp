#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486404, data_10491340, data_1027c8e8,
                            Token, data_10486218, data_1048b624, data_1027c8d8,
                            Token, data_10486204, data_1048b620, data_1027c8c8);

extern "C" bool fn_030d9c24(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
