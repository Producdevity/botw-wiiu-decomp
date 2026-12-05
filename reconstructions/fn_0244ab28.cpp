#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048ae4c, data_1048ae50, data_100b7fd0,
                            Pointer, data_1048a9bc, data_1048a9b8, data_100b7fc0,
                            Pointer, data_10485ed4, data_10486d3c, data_100b7fb0,
                            Pointer, data_10485ed0, data_10486d38, data_100b7fa0);

extern "C" bool fn_0244ab28(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
