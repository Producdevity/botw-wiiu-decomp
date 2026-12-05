#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489f48, data_10489f44, data_1008997c,
                            Pointer, data_10489210, data_1048920c, data_1008996c,
                            Pointer, data_10487130, data_10487158, data_1008995c,
                            Token, data_10485ed4, data_10486d3c, data_1008994c,
                            Token, data_10485ed0, data_10486d38, data_1008993c);

extern "C" bool fn_02341334(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
