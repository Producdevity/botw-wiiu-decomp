#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486330, data_10486334, data_100021f8,
                            Pointer, data_10485ce0, data_10485ce4, data_100021a8,
                            Pointer, data_10485cd8, data_10485cdc, data_10002198,
                            Pointer, data_10485cd0, data_10485cd4, data_10002178);

extern "C" bool fn_0200af1c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
