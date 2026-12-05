#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048625c, data_10490298, data_101a88c0,
                            Token, data_10486250, data_10490294, data_101a87c0,
                            Token, data_10486240, data_1048b124, data_101a8790);

extern "C" bool fn_02af074c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
