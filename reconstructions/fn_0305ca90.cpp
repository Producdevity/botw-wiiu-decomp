#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10492234, data_10492238, data_10259ff8,
                            Pointer, data_10485f00, data_10491374, data_10259d60,
                            Pointer, data_10485ef8, data_10491370, data_10259d40,
                            Pointer, data_10485ef4, data_10491324, data_10259b98);

extern "C" bool fn_0305ca90(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
