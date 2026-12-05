#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d9e0, data_1048d9e4, data_10151aa0,
                            Pointer, data_1048b1b4, data_1048b1b8, data_10151a90,
                            Pointer, data_10485ed8, data_10486e88, data_10151a80,
                            Pointer, data_10485ed0, data_10486d38, data_10151a70);

extern "C" bool fn_02899934(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
