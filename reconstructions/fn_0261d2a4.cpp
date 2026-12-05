#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048bfe4, data_1048bfe8, data_100f84b8,
                            Token, data_10485ed8, data_10486e88, data_100f84a8,
                            Token, data_10485ed0, data_10486d38, data_100f8498);

extern "C" bool fn_0261d2a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
