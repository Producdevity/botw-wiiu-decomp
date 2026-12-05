#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486c40, data_1048e520, data_101bf648,
                            Token, data_10485cd8, data_10485cdc, data_101bf638,
                            Token, data_10485cd0, data_10485cd4, data_101bf528);

extern "C" bool fn_02c0db68(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
