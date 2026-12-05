#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104871ac, data_104871b0, data_10012498,
                            Pointer, data_10486e14, data_10486e18, data_10012488,
                            Pointer, data_10485ed4, data_10486d3c, data_10012478,
                            Pointer, data_10485ed0, data_10486d38, data_10012468);

extern "C" bool fn_02092d50(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
