#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487838, data_10487834, data_100209d8,
                            Pointer, data_104875b8, data_104875bc, data_100209c8,
                            Pointer, data_10485ed4, data_10486d3c, data_100209b8,
                            Pointer, data_10485ed0, data_10486d38, data_100209a8);

extern "C" bool fn_020feec0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
