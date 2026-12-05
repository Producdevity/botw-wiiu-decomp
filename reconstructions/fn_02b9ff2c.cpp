#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fbf4, data_10490554, data_101b3890,
                            Pointer, data_10487130, data_10487158, data_101b3880,
                            Pointer, data_10485ed4, data_10486d3c, data_101b3870,
                            Pointer, data_10485ed0, data_10486d38, data_101b3860);

extern "C" bool fn_02b9ff2c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
