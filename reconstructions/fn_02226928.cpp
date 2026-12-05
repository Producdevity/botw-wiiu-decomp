#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104888d4, data_104888d8, data_1005af58,
                            Pointer, data_104888cc, data_104888d0, data_1005af48,
                            Pointer, data_10485ed4, data_10486d3c, data_1005af28,
                            Pointer, data_10485ed0, data_10486d38, data_1005af18);

extern "C" bool fn_02226928(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
