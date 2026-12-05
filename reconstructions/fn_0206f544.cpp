#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486e08, data_10486e04, data_1000b6cc,
                            Pointer, data_10486d58, data_10486d54, data_1000b6bc,
                            Pointer, data_10485ed4, data_10486d3c, data_1000b6ac,
                            Pointer, data_10485ed0, data_10486d38, data_1000b69c);

extern "C" bool fn_0206f544(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
