#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048aa38, data_1048aa3c, data_100ab90c,
                            Pointer, data_1048aa24, data_1048aa20, data_100ab8fc,
                            Pointer, data_10485ed4, data_10486d3c, data_100ab8ec,
                            Pointer, data_10485ed0, data_10486d38, data_100ab8dc);

extern "C" bool fn_02407850(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
