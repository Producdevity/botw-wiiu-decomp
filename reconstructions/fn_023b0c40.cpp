#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104872b4, data_104872b8, data_1009d9f8,
                            Pointer, data_10487130, data_10487158, data_1009d9e8,
                            Pointer, data_10485ed4, data_10486d3c, data_1009d9d8,
                            Pointer, data_10485ed0, data_10486d38, data_1009d9c8);

extern "C" bool fn_023b0c40(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
