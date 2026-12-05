#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486554, data_10492c5c, data_102a2fd8,
                            Token, data_10486550, data_104927ec, data_102a2fc8,
                            Token, data_10486548, data_104927e4, data_102a2fa8);

extern "C" bool fn_032a0dc0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
