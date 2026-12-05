#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b6fc, data_1048b700, data_100d71a8,
                            Token, data_10485ed8, data_10486e88, data_100d7198,
                            Token, data_10485ed0, data_10486d38, data_100d7188);

extern "C" bool fn_0252f7dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
