#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b8fc, data_1048b8f8, data_100de220,
                            Token, data_10485ed8, data_10486e88, data_100de210,
                            Token, data_10485ed0, data_10486d38, data_100de200);

extern "C" bool fn_02559cec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
