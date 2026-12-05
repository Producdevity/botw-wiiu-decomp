#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b2cc, data_1048b2d0, data_100ca1a0,
                            Token, data_10485ed8, data_10486e88, data_100ca190,
                            Token, data_10485ed0, data_10486d38, data_100ca180);

extern "C" bool fn_024d5f14(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
