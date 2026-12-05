#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048ba90, data_1048ba94, data_100e2314,
                            Token, data_10485ed8, data_10486e88, data_100e2304,
                            Token, data_10485ed0, data_10486d38, data_100e22f4);

extern "C" bool fn_0256d0c4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
