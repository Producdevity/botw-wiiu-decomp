#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104928f0, data_104928f4, data_102992f0,
                            Pointer, data_10485f00, data_10491374, data_102990a0,
                            Pointer, data_10485ef8, data_10491370, data_10299020,
                            Pointer, data_10485ef4, data_10491324, data_10298f00);

extern "C" bool fn_0325a794(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
