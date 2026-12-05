#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048ffcc, data_1049106c, data_101d5548,
                            Pointer, data_10487fcc, data_10487fd0, data_101d54a0,
                            Pointer, data_10485ed4, data_10486d3c, data_101d5490,
                            Pointer, data_10485ed0, data_10486d38, data_101d5480);

extern "C" bool fn_02cbe1d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
