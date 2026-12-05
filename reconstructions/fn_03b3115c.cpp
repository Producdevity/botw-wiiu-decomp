#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490bb8, data_10497600, data_10372edc,
                            Token, data_10490bb0, data_104974dc, data_10372e84,
                            Token, data_10490ba8, data_10493bd0, data_10372cf4);

extern "C" bool fn_03b3115c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
