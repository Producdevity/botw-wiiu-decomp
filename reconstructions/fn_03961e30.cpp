#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104873f4, data_1049733c, data_10343704,
                            Token, data_104873e4, data_10495dc4, data_103436f4,
                            Token, data_10486300, data_10495dac, data_103436e4);

extern "C" bool fn_03961e30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
