#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104898b0, data_104898ac, data_10076b58,
                            Pointer, data_10487130, data_10487158, data_10076b20,
                            Pointer, data_10485ed4, data_10486d3c, data_10076b10,
                            Pointer, data_10485ed0, data_10486d38, data_10076b00);

extern "C" bool fn_022cdb34(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
