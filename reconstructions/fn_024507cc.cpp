#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048aeb0, data_1048aeac, data_100b9004,
                            Pointer, data_10487e98, data_10487e9c, data_100b8ff4,
                            Pointer, data_10485ed4, data_10486d3c, data_100b8fe4,
                            Pointer, data_10485ed0, data_10486d38, data_100b8fd4);

extern "C" bool fn_024507cc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
