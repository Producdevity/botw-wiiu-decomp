#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a004, data_1048a008, data_1008c398,
                            Token, data_10485ed4, data_10486d3c, data_1008c388,
                            Token, data_10485ed0, data_10486d38, data_1008c378);

extern "C" bool fn_0234e4dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
