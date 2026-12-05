#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b194, data_1048b198, data_100c7968,
                            Token, data_10485ed8, data_10486e88, data_100c7958,
                            Token, data_10485ed0, data_10486d38, data_100c7948);

extern "C" bool fn_024c2f44(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
