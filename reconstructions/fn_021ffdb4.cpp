#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488a74, data_10488a78, data_10051564,
                            Pointer, data_104888cc, data_104888d0, data_10051554,
                            Pointer, data_10485ed4, data_10486d3c, data_10051544,
                            Pointer, data_10485ed0, data_10486d38, data_10051534);

extern "C" bool fn_021ffdb4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
