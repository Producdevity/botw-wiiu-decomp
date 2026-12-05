#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048733c, data_10487340, data_100162d0,
                            Pointer, data_10487334, data_10487338, data_100162c0,
                            Pointer, data_10485ed4, data_10486d3c, data_100162b0,
                            Pointer, data_10485ed0, data_10486d38, data_100162a0);

extern "C" bool fn_020be3bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
