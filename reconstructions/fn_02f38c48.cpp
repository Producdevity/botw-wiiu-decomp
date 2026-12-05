#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10491e68, data_10491e64, data_1022a8c8,
                            Pointer, data_10485f08, data_1048b0d8, data_1022a8b8,
                            Pointer, data_10485eec, data_104868ec, data_1022a8a8,
                            Pointer, data_10485ee8, data_10486a8c, data_1022a898);

extern "C" bool fn_02f38c48(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
