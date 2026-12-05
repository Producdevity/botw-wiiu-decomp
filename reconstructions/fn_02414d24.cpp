#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048ab04, data_1048ab08, data_100ae0e8,
                            Token, data_10485ed4, data_10486d3c, data_100ae0d8,
                            Token, data_10485ed0, data_10486d38, data_100ae0c8);

extern "C" bool fn_02414d24(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
