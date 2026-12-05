#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104899f4, data_104899f8, data_1007ae80,
                            Pointer, data_104897e0, data_104897dc, data_1007ae70,
                            Pointer, data_10485ed4, data_10486d3c, data_1007ae38,
                            Pointer, data_10485ed0, data_10486d38, data_1007ae28);

extern "C" bool fn_022ed3cc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
