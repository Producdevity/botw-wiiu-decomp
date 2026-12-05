#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486ff8, data_10490b28, data_101c0f5c,
                            Token, data_10486208, data_10490b24, data_101c0f1c,
                            Token, data_104861f8, data_10490b20, data_101c0f0c);

extern "C" bool fn_02c21c64(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
