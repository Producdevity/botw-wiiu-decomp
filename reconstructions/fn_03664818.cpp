#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048af3c, data_10495c84, data_10301ba4,
                            Token, data_10486550, data_104927ec, data_10301b94,
                            Token, data_10486548, data_104927e4, data_10301b84);

extern "C" bool fn_03664818(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
