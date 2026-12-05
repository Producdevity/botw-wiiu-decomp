#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048db28, data_1048db2c, data_101570cc,
                            Token, data_10485ed8, data_10486e88, data_101570bc,
                            Token, data_10485ed0, data_10486d38, data_101570ac);

extern "C" bool fn_028be844(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
