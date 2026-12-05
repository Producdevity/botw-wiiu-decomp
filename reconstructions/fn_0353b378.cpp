#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104941cc, data_104941d0, data_102db10c,
                            Token, data_10485eec, data_104868ec, data_102db084,
                            Token, data_10485ee8, data_10486a8c, data_102db074);

extern "C" bool fn_0353b378(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
