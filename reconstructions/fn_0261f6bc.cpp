#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048c000, data_1048bffc, data_100f8a04,
                            Token, data_10485ed8, data_10486e88, data_100f89f4,
                            Token, data_10485ed0, data_10486d38, data_100f89e4);

extern "C" bool fn_0261f6bc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
