#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048678c, data_10486790, data_100bee34,
                            Pointer, data_10485ce0, data_10485ce4, data_100bee14,
                            Pointer, data_10485cd8, data_10485cdc, data_100bede4,
                            Pointer, data_10485cd0, data_10485cd4, data_100bedd4);

extern "C" bool fn_02474d2c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
