#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fc64, data_104905c8, data_101b8760,
                            Token, data_10485ed4, data_10486d3c, data_101b8750,
                            Token, data_10485ed0, data_10486d38, data_101b8740);

extern "C" bool fn_02bc6210(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
