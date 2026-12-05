#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a1f8, data_1048a1fc, data_10091eac,
                            Pointer, data_1048a1f0, data_1048a1f4, data_10091e9c,
                            Pointer, data_10485ed4, data_10486d3c, data_10091e8c,
                            Pointer, data_10485ed0, data_10486d38, data_10091e7c);

extern "C" bool fn_02370fb4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
