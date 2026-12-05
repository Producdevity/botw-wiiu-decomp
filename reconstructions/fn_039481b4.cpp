#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048628c, data_10492668, data_1033f91c,
                            Token, data_10486280, data_10492664, data_1033f8ec,
                            Token, data_1048627c, data_10492660, data_1033f8dc);

extern "C" bool fn_039481b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
