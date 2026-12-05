#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489b00, data_10489afc, data_1007d3f0,
                            Pointer, data_10487558, data_1048755c, data_1007d3e0,
                            Pointer, data_10485ed4, data_10486d3c, data_1007d3d0,
                            Pointer, data_10485ed0, data_10486d38, data_1007d3c0);

extern "C" bool fn_022fc5ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
