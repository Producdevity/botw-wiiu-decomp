#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1049668c, data_104973d8, data_1035a010,
                            Token, data_10496688, data_104973e0, data_1035a000,
                            Token, data_10486730, data_10490b5c, data_10359f88);

extern "C" bool fn_03a220cc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
