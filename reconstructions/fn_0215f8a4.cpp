#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487ec0, data_10487ec4, data_100317d8,
                            Pointer, data_10487eb8, data_10487ebc, data_100317c8,
                            Pointer, data_10485ed4, data_10486d3c, data_100317b8,
                            Pointer, data_10485ed0, data_10486d38, data_100317a8);

extern "C" bool fn_0215f8a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
