#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487868, data_10487864, data_100216e8,
                            Pointer, data_1048784c, data_10487850, data_100216d8,
                            Pointer, data_10485ed4, data_10486d3c, data_100216b8,
                            Pointer, data_10485ed0, data_10486d38, data_100216a8);

extern "C" bool fn_02104b70(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
