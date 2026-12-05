#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104895c0, data_104895c4, data_1006fea0,
                            Pointer, data_104874d8, data_104874dc, data_1006fe90,
                            Pointer, data_10485ed4, data_10486d3c, data_1006fe80,
                            Pointer, data_10485ed0, data_10486d38, data_1006fe70);

extern "C" bool fn_0229fafc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
