#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10490180, data_10490658, data_101be444,
                            Pointer, data_10490160, data_10490638, data_101be434,
                            Pointer, data_10485ed8, data_10486e88, data_101be424,
                            Pointer, data_10485ed0, data_10486d38, data_101be414);

extern "C" bool fn_02bff638(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
