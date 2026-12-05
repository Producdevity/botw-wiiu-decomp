#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10495d78, data_10496bd0, data_1033790c,
                            Token, data_10495d74, data_10496be0, data_103378fc,
                            Token, data_10490490, data_104957dc, data_103378ec);

extern "C" bool fn_039109e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
