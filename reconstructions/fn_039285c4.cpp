#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490498, data_10495d48, data_103398d8,
                            Token, data_10490494, data_10495d40, data_103398c8,
                            Token, data_10490490, data_104957dc, data_103398b8);

extern "C" bool fn_039285c4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
