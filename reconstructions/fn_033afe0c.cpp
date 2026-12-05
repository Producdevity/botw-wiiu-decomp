#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048823c, data_10488240, data_102ba324,
                            Token, data_10485cd8, data_10485cdc, data_102ba314,
                            Token, data_10485cd0, data_10485cd4, data_102ba29c);

extern "C" bool fn_033afe0c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
