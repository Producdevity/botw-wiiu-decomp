#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10485cc8, data_10485ccc, data_10000034,
                            Pointer, data_10485ce0, data_10485ce4, data_10000024,
                            Pointer, data_10485cd8, data_10485cdc, data_10000014,
                            Pointer, data_10485cd0, data_10485cd4, data_10000004);

extern "C" bool fn_020008e0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
