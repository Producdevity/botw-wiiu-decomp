#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486d70, data_10486d74, data_1000b044,
                            Pointer, data_10486d68, data_10486d6c, data_1000b034,
                            Pointer, data_10485ed4, data_10486d3c, data_1000b024,
                            Pointer, data_10485ed0, data_10486d38, data_1000b014);

extern "C" bool fn_0206b63c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
