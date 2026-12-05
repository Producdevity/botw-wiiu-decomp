#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104876bc, data_104876c0, data_1001d048,
                            Pointer, data_104876a4, data_104876a0, data_1001d038,
                            Pointer, data_10485ed4, data_10486d3c, data_1001d028,
                            Pointer, data_10485ed0, data_10486d38, data_1001d018);

extern "C" bool fn_020e9050(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
