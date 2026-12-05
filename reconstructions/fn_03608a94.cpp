#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486700, data_10486f80, data_102f908c,
                            Token, data_104866fc, data_10486f7c, data_102f904c,
                            Token, data_104866f8, data_10486f78, data_102f8f84);

extern "C" bool fn_03608a94(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
