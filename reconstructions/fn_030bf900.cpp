#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10485d4c, data_104924d0, data_1027b258,
                            Token, data_10485d48, data_10490d34, data_1027b248,
                            Token, data_10485d44, data_10490d30, data_1027b238);

extern "C" bool fn_030bf900(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
