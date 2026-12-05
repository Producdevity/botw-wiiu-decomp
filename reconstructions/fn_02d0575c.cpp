#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490200, data_104911a8, data_101df340,
                            Token, data_10485ed8, data_10486e88, data_101df330,
                            Token, data_10485ed0, data_10486d38, data_101df320);

extern "C" bool fn_02d0575c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
