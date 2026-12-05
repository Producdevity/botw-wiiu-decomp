#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486cf4, data_1049669c, data_1032b9f8,
                            Pointer, data_10485f08, data_1048b0d8, data_1032b940,
                            Pointer, data_10485eec, data_104868ec, data_1032b920,
                            Pointer, data_10485ee8, data_10486a8c, data_1032b8a8);

extern "C" bool fn_03882a50(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
