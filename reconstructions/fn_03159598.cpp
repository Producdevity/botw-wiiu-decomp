#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b1ec, data_1048b1f0, data_10287a14,
                            Pointer, data_1048b1e4, data_1048b1e8, data_10287a04,
                            Pointer, data_10485ed8, data_10486e88, data_102879f4,
                            Pointer, data_10485ed0, data_10486d38, data_102879e4);

extern "C" bool fn_03159598(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
