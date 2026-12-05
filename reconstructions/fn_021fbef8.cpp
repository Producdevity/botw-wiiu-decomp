#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488a00, data_10488a04, data_1005042c,
                            Pointer, data_104889f0, data_104889f4, data_1005041c,
                            Pointer, data_10485ed4, data_10486d3c, data_1005040c,
                            Pointer, data_10485ed0, data_10486d38, data_100503fc);

extern "C" bool fn_021fbef8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
