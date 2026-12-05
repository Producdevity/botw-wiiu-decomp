#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104889f8, data_104889fc, data_10050240,
                            Pointer, data_104889f0, data_104889f4, data_10050230,
                            Pointer, data_10485ed4, data_10486d3c, data_10050220,
                            Pointer, data_10485ed0, data_10486d38, data_10050210);

extern "C" bool fn_021fbc14(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
