#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b478, data_1048b47c, data_100cf8e8,
                            Pointer, data_1048b470, data_1048b474, data_100cf8d8,
                            Pointer, data_10485ed8, data_10486e88, data_100cf8c8,
                            Pointer, data_10485ed0, data_10486d38, data_100cf8b8);

extern "C" bool fn_024f919c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
