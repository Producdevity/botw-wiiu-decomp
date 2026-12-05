#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488714, data_10488718, data_100492c8,
                            Pointer, data_10486f4c, data_10486f50, data_100492b8,
                            Pointer, data_10485ed4, data_10486d3c, data_100492a8,
                            Pointer, data_10485ed0, data_10486d38, data_10049298);

extern "C" bool fn_021dcaf0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
