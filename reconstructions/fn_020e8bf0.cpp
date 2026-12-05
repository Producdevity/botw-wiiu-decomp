#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104876b4, data_104876b8, data_1001ce5c,
                            Pointer, data_104876a4, data_104876a0, data_1001ce4c,
                            Pointer, data_10485ed4, data_10486d3c, data_1001ce3c,
                            Pointer, data_10485ed0, data_10486d38, data_1001ce2c);

extern "C" bool fn_020e8bf0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
