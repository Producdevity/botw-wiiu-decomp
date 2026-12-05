#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487448, data_10496658, data_1034386c,
                            Token, data_104873f8, data_10495dd4, data_1034385c,
                            Token, data_10486300, data_10495dac, data_1034384c);

extern "C" bool fn_0396435c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
