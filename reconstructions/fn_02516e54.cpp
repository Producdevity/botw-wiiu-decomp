#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b654, data_1048b658, data_100d5058,
                            Token, data_10485ed8, data_10486e88, data_100d5048,
                            Token, data_10485ed0, data_10486d38, data_100d5038);

extern "C" bool fn_02516e54(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
