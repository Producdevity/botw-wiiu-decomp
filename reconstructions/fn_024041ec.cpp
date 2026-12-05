#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a9e0, data_1048a9e4, data_100aae74,
                            Pointer, data_10487514, data_10487510, data_100aae64,
                            Pointer, data_10485ed4, data_10486d3c, data_100aae54,
                            Pointer, data_10485ed0, data_10486d38, data_100aae44);

extern "C" bool fn_024041ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
