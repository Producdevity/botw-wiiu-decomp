#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b0ec, data_1048b0f0, data_102afee4,
                            Pointer, data_104870d8, data_1048b0dc, data_102afed4,
                            Pointer, data_10485cd8, data_10485cdc, data_102afec4,
                            Pointer, data_10485cd0, data_10485cd4, data_102afeb4);

extern "C" bool fn_03322c18(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
