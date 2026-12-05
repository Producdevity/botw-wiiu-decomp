#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048a284, data_1048a280, data_10093908,
                            Pointer, data_1048a27c, data_1048a278, data_100938f8,
                            Pointer, data_1048a274, data_1048a270, data_100938e8,
                            Token, data_10485ed4, data_10486d3c, data_100938d8,
                            Token, data_10485ed0, data_10486d38, data_100938c8);

extern "C" bool fn_0237c748(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
