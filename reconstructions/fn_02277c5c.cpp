#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489350, data_1048934c, data_10069cfc,
                            Pointer, data_1048926c, data_10489270, data_10069cec,
                            Pointer, data_10485ed4, data_10486d3c, data_10069cdc,
                            Pointer, data_10485ed0, data_10486d38, data_10069ccc);

extern "C" bool fn_02277c5c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
