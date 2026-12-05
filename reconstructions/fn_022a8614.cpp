#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487fac, data_10487fb0, data_10071bcc,
                            Token, data_10485ed4, data_10486d3c, data_10071bbc,
                            Token, data_10485ed0, data_10486d38, data_10071bac);

extern "C" bool fn_022a8614(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
