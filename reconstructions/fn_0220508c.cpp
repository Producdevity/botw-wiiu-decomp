#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488ab8, data_10488ab4, data_10052604,
                            Pointer, data_10487920, data_1048791c, data_100525f4,
                            Pointer, data_10485ed4, data_10486d3c, data_100525e4,
                            Pointer, data_10485ed0, data_10486d38, data_100525d4);

extern "C" bool fn_0220508c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
