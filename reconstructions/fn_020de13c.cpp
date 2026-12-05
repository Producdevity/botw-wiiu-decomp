#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048764c, data_10487650, data_1001be80,
                            Pointer, data_10487644, data_10487648, data_1001be70,
                            Pointer, data_10485ed4, data_10486d3c, data_1001be60,
                            Pointer, data_10485ed0, data_10486d38, data_1001be50);

extern "C" bool fn_020de13c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
