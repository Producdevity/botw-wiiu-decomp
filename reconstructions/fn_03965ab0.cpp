#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487404, data_1049667c, data_10344324,
                            Token, data_104873f8, data_10495dd4, data_10344314,
                            Token, data_10486300, data_10495dac, data_10344304);

extern "C" bool fn_03965ab0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
