#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104927f8, data_10496bfc, data_10338dc4,
                            Token, data_10486550, data_104927ec, data_10338db4,
                            Token, data_10486548, data_104927e4, data_10338da4);

extern "C" bool fn_039173ac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
