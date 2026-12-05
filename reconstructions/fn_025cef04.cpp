#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048bd9c, data_1048bda0, data_100ee6e4,
                            Token, data_10485ed8, data_10486e88, data_100ee6d4,
                            Token, data_10485ed0, data_10486d38, data_100ee6c4);

extern "C" bool fn_025cef04(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
