#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104885d0, data_104885d4, data_10044a18,
                            Pointer, data_104885c0, data_104885c4, data_10044a08,
                            Pointer, data_10485ed4, data_10486d3c, data_100449f8,
                            Pointer, data_10485ed0, data_10486d38, data_100449e8);

extern "C" bool fn_021c99a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
