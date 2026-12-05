#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048dab8, data_1048dabc, data_10154938,
                            Token, data_10485ed8, data_10486e88, data_10154928,
                            Token, data_10485ed0, data_10486d38, data_10154918);

extern "C" bool fn_028ab474(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
