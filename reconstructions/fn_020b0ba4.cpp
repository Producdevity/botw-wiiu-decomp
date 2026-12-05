#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487250, data_1048724c, data_10014448,
                            Pointer, data_1048688c, data_104868f0, data_10014438,
                            Pointer, data_10485cd8, data_10485cdc, data_10014400,
                            Pointer, data_10485cd0, data_10485cd4, data_100143f0);

extern "C" bool fn_020b0ba4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
