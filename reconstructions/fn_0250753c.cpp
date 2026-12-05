#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b548, data_1048b54c, data_100d229c,
                            Token, data_10485ed8, data_10486e88, data_100d228c,
                            Token, data_10485ed0, data_10486d38, data_100d227c);

extern "C" bool fn_0250753c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
