#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10491394, data_10491398, data_101ea8e4,
                            Pointer, data_10485f00, data_10491374, data_101ea8c4,
                            Pointer, data_10485ef8, data_10491370, data_101ea8a4,
                            Pointer, data_10485ef4, data_10491324, data_101ea7c4);

extern "C" bool fn_02dbe890(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
