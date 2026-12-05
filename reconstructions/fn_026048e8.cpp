#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048beec, data_1048bef0, data_100f4d04,
                            Token, data_10485ed8, data_10486e88, data_100f4cf4,
                            Token, data_10485ed0, data_10486d38, data_100f4ce4);

extern "C" bool fn_026048e8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
