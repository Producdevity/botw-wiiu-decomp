#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048865c, data_10488660, data_10046ec8,
                            Pointer, data_104875b8, data_104875bc, data_10046eb8,
                            Pointer, data_10485ed4, data_10486d3c, data_10046ea8,
                            Pointer, data_10485ed0, data_10486d38, data_10046e98);

extern "C" bool fn_021d4f6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
