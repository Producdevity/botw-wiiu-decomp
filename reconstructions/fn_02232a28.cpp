#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487b40, data_10487b44, data_1005d13c,
                            Pointer, data_10487388, data_10487384, data_1005d11c,
                            Pointer, data_10487130, data_10487158, data_1005d10c,
                            Token, data_10485ed4, data_10486d3c, data_1005d0fc,
                            Token, data_10485ed0, data_10486d38, data_1005d0ec);

extern "C" bool fn_02232a28(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
