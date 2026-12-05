#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048c7bc, data_1048c7c0, data_101171e8,
                            Token, data_10485ed8, data_10486e88, data_101171d8,
                            Token, data_10485ed0, data_10486d38, data_101171c8);

extern "C" bool fn_026e6974(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
