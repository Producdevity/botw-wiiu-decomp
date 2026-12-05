#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486b3c, data_10486b40, data_10006b8c,
                            Pointer, data_10485ce0, data_10485ce4, data_10006b7c,
                            Pointer, data_10485cd8, data_10485cdc, data_10006b6c,
                            Pointer, data_10485cd0, data_10485cd4, data_10006b5c);

extern "C" bool fn_020368e0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
