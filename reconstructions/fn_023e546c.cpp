#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a81c, data_1048a818, data_100a5f1c,
                            Pointer, data_1048a814, data_1048a810, data_100a5f0c,
                            Pointer, data_10485ed4, data_10486d3c, data_100a5efc,
                            Pointer, data_10485ed0, data_10486d38, data_100a5eec);

extern "C" bool fn_023e546c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
