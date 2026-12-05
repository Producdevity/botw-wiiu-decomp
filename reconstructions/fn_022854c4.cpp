#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489448, data_1048944c, data_1006c82c,
                            Pointer, data_104874b0, data_104874bc, data_1006c79c,
                            Pointer, data_10485ed4, data_10486d3c, data_1006c78c,
                            Pointer, data_10485ed0, data_10486d38, data_1006c77c);

extern "C" bool fn_022854c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
