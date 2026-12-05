#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488e2c, data_10488e30, data_1005a56c,
                            Pointer, data_10487c80, data_10487c84, data_1005a4f4,
                            Pointer, data_10485ed4, data_10486d3c, data_1005a4e4,
                            Pointer, data_10485ed0, data_10486d38, data_1005a4d4);

extern "C" bool fn_02224b20(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
