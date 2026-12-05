#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487ab4, data_10487ab8, data_10027a1c,
                            Token, data_10485ed4, data_10486d3c, data_100279fc,
                            Token, data_10485ed0, data_10486d38, data_100279ec);

extern "C" bool fn_02127304(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
