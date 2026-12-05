#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489af4, data_10489af8, data_1007d280,
                            Pointer, data_10487558, data_1048755c, data_1007d270,
                            Pointer, data_10485ed4, data_10486d3c, data_1007d260,
                            Pointer, data_10485ed0, data_10486d38, data_1007d250);

extern "C" bool fn_022fb96c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
