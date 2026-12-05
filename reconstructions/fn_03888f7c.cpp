#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104966a0, data_104966a4, data_1032c6a8,
                            Pointer, data_10485f00, data_10491374, data_1032c5e8,
                            Pointer, data_10485ef8, data_10491370, data_1032c5c8,
                            Pointer, data_10485ef4, data_10491324, data_1032c540);

extern "C" bool fn_03888f7c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
