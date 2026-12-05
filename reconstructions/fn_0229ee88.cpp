#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104895b8, data_104895bc, data_1006fd38,
                            Pointer, data_104874d8, data_104874dc, data_1006fd28,
                            Pointer, data_10485ed4, data_10486d3c, data_1006fd18,
                            Pointer, data_10485ed0, data_10486d38, data_1006fd08);

extern "C" bool fn_0229ee88(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
