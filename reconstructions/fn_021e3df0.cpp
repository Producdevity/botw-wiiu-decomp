#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104887f0, data_104887ec, data_1004b148,
                            Pointer, data_104887e8, data_104887e4, data_1004b138,
                            Pointer, data_10485ed4, data_10486d3c, data_1004b128,
                            Pointer, data_10485ed0, data_10486d38, data_1004b118);

extern "C" bool fn_021e3df0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
