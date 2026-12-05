#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486440, data_104864a4, data_100c4c58,
                            Pointer, data_10486348, data_104864bc, data_100c4c08,
                            Pointer, data_10485cd8, data_10485cdc, data_100c4bf8,
                            Pointer, data_10485cd0, data_10485cd4, data_100c4aa0);

extern "C" bool fn_024b6100(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
