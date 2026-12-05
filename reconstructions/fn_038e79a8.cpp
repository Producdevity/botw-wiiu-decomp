#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10496484, data_10496858, data_10334704,
                            Token, data_10486280, data_10492664, data_1033465c,
                            Token, data_1048627c, data_10492660, data_1033464c);

extern "C" bool fn_038e79a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
