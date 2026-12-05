#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048710c, data_10487110, data_10026618,
                            Pointer, data_10487104, data_10487108, data_100265e0,
                            Pointer, data_10485ed4, data_10486d3c, data_100265c0,
                            Pointer, data_10485ed0, data_10486d38, data_100265b0);

extern "C" bool fn_0211c414(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
