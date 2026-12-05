#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048839c, data_104883a0, data_1003e4b0,
                            Pointer, data_1048838c, data_10488390, data_1003e4a0,
                            Pointer, data_10485ed4, data_10486d3c, data_1003e490,
                            Pointer, data_10485ed0, data_10486d38, data_1003e480);

extern "C" bool fn_021a6a20(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
