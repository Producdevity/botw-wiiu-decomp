#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b67c, data_1048b680, data_100d5b50,
                            Token, data_10485ed8, data_10486e88, data_100d5b40,
                            Token, data_10485ed0, data_10486d38, data_100d5b30);

extern "C" bool fn_0251d86c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
