#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488eb8, data_10488eb4, data_100c0954,
                            Pointer, data_10485ce0, data_10485ce4, data_100c0944,
                            Pointer, data_10485cd8, data_10485cdc, data_100c0934,
                            Pointer, data_10485cd0, data_10485cd4, data_100c0924);

extern "C" bool fn_0247eff8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
