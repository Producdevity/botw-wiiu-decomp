#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fc14, data_10490578, data_101b5128,
                            Token, data_10485ed4, data_10486d3c, data_101b5108,
                            Token, data_10485ed0, data_10486d38, data_101b50f8);

extern "C" bool fn_02ba8ae0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
