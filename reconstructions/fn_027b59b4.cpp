#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048ce90, data_1048ce94, data_101304e4,
                            Token, data_10485ed8, data_10486e88, data_101304d4,
                            Token, data_10485ed0, data_10486d38, data_101304c4);

extern "C" bool fn_027b59b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
