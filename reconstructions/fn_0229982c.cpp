#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489548, data_1048954c, data_1006e558,
                            Pointer, data_104894e0, data_104894e4, data_1006e548,
                            Pointer, data_10485ed4, data_10486d3c, data_1006e538,
                            Pointer, data_10485ed0, data_10486d38, data_1006e528);

extern "C" bool fn_0229982c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
