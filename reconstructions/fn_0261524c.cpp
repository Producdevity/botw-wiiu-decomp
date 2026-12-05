#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bf8c, data_1048bf90, data_100f6ff0,
                            Pointer, data_1048b260, data_1048b25c, data_100f6fe0,
                            Pointer, data_10485ed8, data_10486e88, data_100f6fd0,
                            Pointer, data_10485ed0, data_10486d38, data_100f6fc0);

extern "C" bool fn_0261524c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
