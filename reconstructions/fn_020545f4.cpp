#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486c08, data_10486c04, data_100090e4,
                            Pointer, data_10485ce0, data_10485ce4, data_100090d4,
                            Pointer, data_10485cd8, data_10485cdc, data_1000909c,
                            Pointer, data_10485cd0, data_10485cd4, data_10009024);

extern "C" bool fn_020545f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
