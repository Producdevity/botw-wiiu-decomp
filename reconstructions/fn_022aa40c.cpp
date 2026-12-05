#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489680, data_10489684, data_10072000,
                            Token, data_10485ed4, data_10486d3c, data_10071ff0,
                            Token, data_10485ed0, data_10486d38, data_10071fe0);

extern "C" bool fn_022aa40c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
