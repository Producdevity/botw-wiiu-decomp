#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048d790, data_1048d794, data_10149d20,
                            Token, data_10485ed8, data_10486e88, data_10149d10,
                            Token, data_10485ed0, data_10486d38, data_10149d00);

extern "C" bool fn_0286c9c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
