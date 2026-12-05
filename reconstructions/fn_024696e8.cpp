#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a0ac, data_1048a0b0, data_100bd438,
                            Pointer, data_10487c38, data_10487c3c, data_100bd428,
                            Pointer, data_10485ed4, data_10486d3c, data_100bd418,
                            Pointer, data_10485ed0, data_10486d38, data_100bd408);

extern "C" bool fn_024696e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
