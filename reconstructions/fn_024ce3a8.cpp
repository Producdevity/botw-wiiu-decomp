#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b27c, data_1048b280, data_100c9434,
                            Token, data_10485ed8, data_10486e88, data_100c9424,
                            Token, data_10485ed0, data_10486d38, data_100c9414);

extern "C" bool fn_024ce3a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
