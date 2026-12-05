#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488494, data_10488498, data_10041290,
                            Token, data_10485ed4, data_10486d3c, data_10041280,
                            Token, data_10485ed0, data_10486d38, data_10041270);

extern "C" bool fn_021b78b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
