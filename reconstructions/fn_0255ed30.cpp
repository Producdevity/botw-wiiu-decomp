#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b954, data_1048b958, data_100df4f4,
                            Token, data_10485ed8, data_10486e88, data_100df4e4,
                            Token, data_10485ed0, data_10486d38, data_100df4d4);

extern "C" bool fn_0255ed30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
