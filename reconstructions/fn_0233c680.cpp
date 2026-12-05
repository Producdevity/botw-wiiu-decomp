#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489eec, data_10489ef0, data_100889fc,
                            Pointer, data_10489ecc, data_10489ed0, data_100889ec,
                            Pointer, data_10485ed4, data_10486d3c, data_100889dc,
                            Pointer, data_10485ed0, data_10486d38, data_100889cc);

extern "C" bool fn_0233c680(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
