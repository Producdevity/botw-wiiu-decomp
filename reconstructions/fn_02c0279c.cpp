#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10490190, data_10490b00, data_101bed04,
                            Pointer, data_10490160, data_10490638, data_101becf4,
                            Pointer, data_10485ed8, data_10486e88, data_101bece4,
                            Pointer, data_10485ed0, data_10486d38, data_101becd4);

extern "C" bool fn_02c0279c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
