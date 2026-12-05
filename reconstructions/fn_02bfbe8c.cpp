#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1049016c, data_10490644, data_101bd8a8,
                            Pointer, data_10490160, data_10490638, data_101bd898,
                            Pointer, data_10485ed8, data_10486e88, data_101bd888,
                            Pointer, data_10485ed0, data_10486d38, data_101bd878);

extern "C" bool fn_02bfbe8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
