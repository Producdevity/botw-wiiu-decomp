#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fdd8, data_10492cec, data_102a821c,
                            Pointer, data_104874b0, data_104874bc, data_102a820c,
                            Pointer, data_10485ed4, data_10486d3c, data_102a81fc,
                            Pointer, data_10485ed0, data_10486d38, data_102a81ec);

extern "C" bool fn_032ca67c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
