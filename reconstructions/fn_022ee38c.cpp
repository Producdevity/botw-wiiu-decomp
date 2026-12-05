#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489a0c, data_10489a08, data_1007b1d0,
                            Pointer, data_104874b0, data_104874bc, data_1007b1c0,
                            Pointer, data_10485ed4, data_10486d3c, data_1007b1b0,
                            Pointer, data_10485ed0, data_10486d38, data_1007b1a0);

extern "C" bool fn_022ee38c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
