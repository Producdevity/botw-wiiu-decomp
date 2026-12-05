#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a75c, data_1048a760, data_100a2fc4,
                            Pointer, data_1048a758, data_1048a754, data_100a2fb4,
                            Pointer, data_10485ed4, data_10486d3c, data_100a2fa4,
                            Pointer, data_10485ed0, data_10486d38, data_100a2f94);

extern "C" bool fn_023d0dd8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
