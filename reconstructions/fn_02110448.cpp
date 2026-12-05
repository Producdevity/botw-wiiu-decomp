#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048793c, data_10487940, data_10023fd8,
                            Token, data_10485ed4, data_10486d3c, data_10023fc8,
                            Token, data_10485ed0, data_10486d38, data_10023fb8);

extern "C" bool fn_02110448(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
