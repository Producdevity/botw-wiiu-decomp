#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104895a8, data_104895ac, data_1006fa64,
                            Pointer, data_104895a0, data_104895a4, data_1006fa54,
                            Pointer, data_10485ed4, data_10486d3c, data_1006fa44,
                            Pointer, data_10485ed0, data_10486d38, data_1006fa34);

extern "C" bool fn_0229e504(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
