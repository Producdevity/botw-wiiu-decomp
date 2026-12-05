#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048ae9c, data_1048aea0, data_100b8df8,
                            Pointer, data_10487e98, data_10487e9c, data_100b8de8,
                            Pointer, data_10485ed4, data_10486d3c, data_100b8dd8,
                            Pointer, data_10485ed0, data_10486d38, data_100b8dc8);

extern "C" bool fn_0244e930(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
