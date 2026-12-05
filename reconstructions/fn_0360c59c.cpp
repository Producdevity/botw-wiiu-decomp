#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1049224c, data_10495b40, data_102fa1a8,
                            Pointer, data_10486700, data_10486f80, data_102fa188,
                            Pointer, data_104866fc, data_10486f7c, data_102fa178,
                            Pointer, data_104866f8, data_10486f78, data_102fa058);

extern "C" bool fn_0360c59c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
