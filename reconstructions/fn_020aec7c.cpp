#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486d90, data_10486d94, data_10012f8c,
                            Pointer, data_10485ce0, data_10485ce4, data_10012f6c,
                            Pointer, data_10485cd8, data_10485cdc, data_10012f5c,
                            Pointer, data_10485cd0, data_10485cd4, data_10012dcc);

extern "C" bool fn_020aec7c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
