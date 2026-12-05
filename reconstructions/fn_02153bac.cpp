#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487df0, data_10487df4, data_1002f6fc,
                            Pointer, data_10487de8, data_10487dec, data_1002f6ec,
                            Pointer, data_10485ed4, data_10486d3c, data_1002f6dc,
                            Pointer, data_10485ed0, data_10486d38, data_1002f6cc);

extern "C" bool fn_02153bac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
