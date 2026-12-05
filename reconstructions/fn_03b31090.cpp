#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490bb4, data_104974e8, data_10372e94,
                            Token, data_10490bac, data_10493bcc, data_10372e74,
                            Token, data_10490ba4, data_10493bd8, data_10372cf4);

extern "C" bool fn_03b31090(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
