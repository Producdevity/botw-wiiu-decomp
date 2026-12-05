#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487de8, data_10487dec, data_1002f5ac,
                            Token, data_10485ed4, data_10486d3c, data_1002f59c,
                            Token, data_10485ed0, data_10486d38, data_1002f58c);

extern "C" bool fn_02153668(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
