#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104892c8, data_1048b1fc, data_100f1414,
                            Token, data_10485ed8, data_10486e88, data_100f1404,
                            Token, data_10485ed0, data_10486d38, data_100f13f4);

extern "C" bool fn_025e93a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
