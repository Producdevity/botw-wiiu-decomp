#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486b18, data_10486b14, data_10005de8,
                            Pointer, data_10486b10, data_10486b0c, data_10005da0,
                            Pointer, data_10485cd8, data_10485cdc, data_10005d90,
                            Pointer, data_10485cd0, data_10485cd4, data_10005d80);

extern "C" bool fn_0202f984(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
