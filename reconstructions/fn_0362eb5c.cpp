#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486564, data_10495c54, data_102fd4fc,
                            Token, data_10486550, data_104927ec, data_102fd4ec,
                            Token, data_10486548, data_104927e4, data_102fd43c);

extern "C" bool fn_0362eb5c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
