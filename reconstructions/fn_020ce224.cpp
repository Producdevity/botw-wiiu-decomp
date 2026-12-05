#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048751c, data_10487518, data_10018f44,
                            Pointer, data_10487514, data_10487510, data_10018f34,
                            Pointer, data_10485ed4, data_10486d3c, data_10018f24,
                            Pointer, data_10485ed0, data_10486d38, data_10018f14);

extern "C" bool fn_020ce224(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
