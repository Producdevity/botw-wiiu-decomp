#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fdec, data_10492d00, data_102a8c2c,
                            Pointer, data_1048fde8, data_10492cfc, data_102a8c1c,
                            Pointer, data_10485ed4, data_10486d3c, data_102a8bfc,
                            Pointer, data_10485ed0, data_10486d38, data_102a8bec);

extern "C" bool fn_032cf4e0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
