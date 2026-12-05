#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104888f4, data_104888f8, data_1004dba0,
                            Pointer, data_104888e4, data_104888e8, data_1004db90,
                            Pointer, data_10485ed4, data_10486d3c, data_1004db80,
                            Pointer, data_10485ed0, data_10486d38, data_1004db70);

extern "C" bool fn_021edd54(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
