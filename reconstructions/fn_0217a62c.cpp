#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104880b0, data_104880b4, data_100369a8,
                            Pointer, data_10487eb8, data_10487ebc, data_10036998,
                            Pointer, data_10485ed4, data_10486d3c, data_10036988,
                            Pointer, data_10485ed0, data_10486d38, data_10036978);

extern "C" bool fn_0217a62c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
