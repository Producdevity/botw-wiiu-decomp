#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104898b4, data_104898b8, data_10076d40,
                            Pointer, data_10487130, data_10487158, data_10076d30,
                            Pointer, data_10485ed4, data_10486d3c, data_10076d20,
                            Pointer, data_10485ed0, data_10486d38, data_10076d10);

extern "C" bool fn_022ce188(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
