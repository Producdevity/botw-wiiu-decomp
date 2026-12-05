#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487184, data_10487188, data_10011d00,
                            Pointer, data_10486d78, data_10486e2c, data_10011cf0,
                            Pointer, data_10485ed4, data_10486d3c, data_10011ce0,
                            Pointer, data_10485ed0, data_10486d38, data_10011cd0);

extern "C" bool fn_0209188c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
