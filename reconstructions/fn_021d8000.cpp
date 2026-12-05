#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104886bc, data_104886c0, data_10047f64,
                            Pointer, data_10488680, data_1048867c, data_10047f54,
                            Pointer, data_10485ed4, data_10486d3c, data_10047f44,
                            Pointer, data_10485ed0, data_10486d38, data_10047f34);

extern "C" bool fn_021d8000(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
