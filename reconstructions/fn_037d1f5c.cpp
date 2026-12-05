#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490bd8, data_10490d20, data_1031cac0,
                            Token, data_10486208, data_10490b24, data_1031caa0,
                            Token, data_104861f8, data_10490b20, data_1031ca70);

extern "C" bool fn_037d1f5c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
