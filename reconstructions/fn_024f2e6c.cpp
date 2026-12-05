#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b450, data_1048b454, data_100ce910,
                            Pointer, data_1048b448, data_1048b44c, data_100ce900,
                            Pointer, data_10485ed8, data_10486e88, data_100ce8f0,
                            Pointer, data_10485ed0, data_10486d38, data_100ce8e0);

extern "C" bool fn_024f2e6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
