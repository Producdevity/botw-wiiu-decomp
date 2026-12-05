#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048aac8, data_1048aac4, data_100ad750,
                            Pointer, data_104875b8, data_104875bc, data_100ad740,
                            Pointer, data_10485ed4, data_10486d3c, data_100ad730,
                            Pointer, data_10485ed0, data_10486d38, data_100ad720);

extern "C" bool fn_02412538(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
