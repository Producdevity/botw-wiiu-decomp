#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104896d0, data_104896d4, data_100728fc,
                            Token, data_10485ed4, data_10486d3c, data_100728ec,
                            Token, data_10485ed0, data_10486d38, data_100728dc);

extern "C" bool fn_022ad70c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
