#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488a84, data_10488a88, data_10051d84,
                            Pointer, data_104888e4, data_104888e8, data_10051d74,
                            Pointer, data_10485ed4, data_10486d3c, data_10051d64,
                            Pointer, data_10485ed0, data_10486d38, data_10051d54);

extern "C" bool fn_022028c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
