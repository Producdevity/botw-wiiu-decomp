#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d384, data_1048d380, data_1013eee4,
                            Pointer, data_1048d0d8, data_1048d0dc, data_1013ee54,
                            Pointer, data_10485ed8, data_10486e88, data_1013ee44,
                            Pointer, data_10485ed0, data_10486d38, data_1013ee34);

extern "C" bool fn_02822880(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
