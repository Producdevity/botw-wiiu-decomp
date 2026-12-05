#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a27c, data_1048a278, data_10093ce0,
                            Pointer, data_1048a274, data_1048a270, data_10093cd0,
                            Pointer, data_10485ed4, data_10486d3c, data_10093cc0,
                            Pointer, data_10485ed0, data_10486d38, data_10093cb0);

extern "C" bool fn_0237ebe0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
