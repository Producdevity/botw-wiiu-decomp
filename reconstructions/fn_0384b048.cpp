#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486380, data_10496648, data_10325ef8,
                            Token, data_1048637c, data_10493bbc, data_10325ed8,
                            Token, data_10485e28, data_10486b20, data_10325ce8);

extern "C" bool fn_0384b048(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
