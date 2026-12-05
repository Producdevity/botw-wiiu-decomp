#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b38c, data_1048b388, data_100cc070,
                            Pointer, data_1048b36c, data_1048b368, data_100cc060,
                            Pointer, data_10485ed8, data_10486e88, data_100cc050,
                            Pointer, data_10485ed0, data_10486d38, data_100cc040);

extern "C" bool fn_024e2f90(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
