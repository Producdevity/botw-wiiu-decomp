#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104873fc, data_10495dd8, data_10328c90,
                            Token, data_104873f8, data_10495dd4, data_10328c80,
                            Token, data_10486300, data_10495dac, data_10328c70);

extern "C" bool fn_03867c38(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
