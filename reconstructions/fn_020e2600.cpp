#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104876ac, data_104876a8, data_1001c924,
                            Pointer, data_104876a4, data_104876a0, data_1001c904,
                            Pointer, data_10485ed4, data_10486d3c, data_1001c8f4,
                            Pointer, data_10485ed0, data_10486d38, data_1001c8e4);

extern "C" bool fn_020e2600(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
