#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b61c, data_1048b618, data_100d46dc,
                            Token, data_10485ed8, data_10486e88, data_100d46cc,
                            Token, data_10485ed0, data_10486d38, data_100d46bc);

extern "C" bool fn_0251352c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
