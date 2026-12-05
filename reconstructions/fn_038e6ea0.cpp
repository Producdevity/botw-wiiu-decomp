#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10493fac, data_10496848, data_103345bc,
                            Pointer, data_10485f08, data_1048b0d8, data_103345ac,
                            Pointer, data_10485eec, data_104868ec, data_1033459c,
                            Pointer, data_10485ee8, data_10486a8c, data_1033458c);

extern "C" bool fn_038e6ea0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
