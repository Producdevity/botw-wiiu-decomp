#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488a08, data_10488a0c, data_10050584,
                            Pointer, data_104889f0, data_104889f4, data_10050574,
                            Pointer, data_10485ed4, data_10486d3c, data_10050564,
                            Pointer, data_10485ed0, data_10486d38, data_10050554);

extern "C" bool fn_021fc278(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
