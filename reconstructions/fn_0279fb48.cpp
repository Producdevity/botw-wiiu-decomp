#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048ce3c, data_1048ce38, data_1012e624,
                            Token, data_10485ed8, data_10486e88, data_1012e614,
                            Token, data_10485ed0, data_10486d38, data_1012e604);

extern "C" bool fn_0279fb48(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
