#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fcd8, data_1049062c, data_101bc828,
                            Pointer, data_1048fbdc, data_10490534, data_101bc818,
                            Pointer, data_10485ed4, data_10486d3c, data_101bc808,
                            Pointer, data_10485ed0, data_10486d38, data_101bc7f8);

extern "C" bool fn_02bf7e8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
