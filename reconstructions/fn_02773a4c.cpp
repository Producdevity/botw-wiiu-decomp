#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486e80, data_10486e84, data_1012a04c,
                            Pointer, data_10486e8c, data_10486e90, data_1012a014,
                            Pointer, data_10485ed8, data_10486e88, data_1012a004,
                            Pointer, data_10485ed0, data_10486d38, data_10129ff4);

extern "C" bool fn_02773a4c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
