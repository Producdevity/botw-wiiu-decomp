#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10485f08, data_1048b0d8, data_1031eea8,
                            Token, data_10485eec, data_104868ec, data_1031ee98,
                            Token, data_10485ee8, data_10486a8c, data_1031ee88);

extern "C" bool fn_037e5a68(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
