#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104868e4, data_104868e8, data_10004cc0,
                            Pointer, data_10485ce0, data_10485ce4, data_10004cb0,
                            Pointer, data_10485cd8, data_10485cdc, data_10004ca0,
                            Pointer, data_10485cd0, data_10485cd4, data_10004c90);

extern "C" bool fn_020244d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
