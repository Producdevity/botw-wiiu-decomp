#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489060, data_10489064, data_100625e0,
                            Pointer, data_10489048, data_1048904c, data_100625d0,
                            Pointer, data_10485ed4, data_10486d3c, data_100625c0,
                            Pointer, data_10485ed0, data_10486d38, data_100625b0);

extern "C" bool fn_02253968(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
