#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490d64, data_10490d68, data_101c5a1c,
                            Token, data_10486200, data_10490d3c, data_101c5984,
                            Token, data_104861f8, data_10490b20, data_101c5944);

extern "C" bool fn_02c4dc78(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
