#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489218, data_10489214, data_10066c8c,
                            Pointer, data_10489210, data_1048920c, data_10066c7c,
                            Pointer, data_10487130, data_10487158, data_10066c6c,
                            Token, data_10485ed4, data_10486d3c, data_10066c5c,
                            Token, data_10485ed0, data_10486d38, data_10066c4c);

extern "C" bool fn_02269744(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
