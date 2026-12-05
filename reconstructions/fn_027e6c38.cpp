#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048cfdc, data_1048cfe0, data_10136628,
                            Token, data_10485ed8, data_10486e88, data_10136618,
                            Token, data_10485ed0, data_10486d38, data_10136608);

extern "C" bool fn_027e6c38(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
