#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fddc, data_10492cf0, data_102a85c0,
                            Pointer, data_104874b0, data_104874bc, data_102a85b0,
                            Pointer, data_10485ed4, data_10486d3c, data_102a85a0,
                            Pointer, data_10485ed0, data_10486d38, data_102a8590);

extern "C" bool fn_032cc44c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
