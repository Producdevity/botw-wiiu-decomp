#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10490184, data_10490afc, data_101be6bc,
                            Pointer, data_10490160, data_10490638, data_101be69c,
                            Pointer, data_10485ed8, data_10486e88, data_101be68c,
                            Pointer, data_10485ed0, data_10486d38, data_101be67c);

extern "C" bool fn_02c0202c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
