#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104886f4, data_104886f8, data_10048dd8,
                            Pointer, data_10486f4c, data_10486f50, data_10048da0,
                            Pointer, data_10485ed4, data_10486d3c, data_10048d90,
                            Pointer, data_10485ed0, data_10486d38, data_10048d80);

extern "C" bool fn_021dbd48(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
