#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a3cc, data_1048a3d0, data_10097b40,
                            Pointer, data_10489024, data_10489028, data_10097ae0,
                            Pointer, data_10485ed4, data_10486d3c, data_10097aa8,
                            Pointer, data_10485ed0, data_10486d38, data_10097a98);

extern "C" bool fn_02395a0c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
