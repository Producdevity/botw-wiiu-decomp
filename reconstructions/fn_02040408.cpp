#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486bbc, data_10486bec, data_10007f04,
                            Token, data_10486b60, data_10486b9c, data_10007ef4,
                            Token, data_104868a4, data_10486b30, data_10007ed4);

extern "C" bool fn_02040408(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
