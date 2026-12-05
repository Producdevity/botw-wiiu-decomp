#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488018, data_1048801c, data_10034ce0,
                            Pointer, data_10487894, data_10487898, data_10034cd0,
                            Pointer, data_10485ed4, data_10486d3c, data_10034cc0,
                            Pointer, data_10485ed0, data_10486d38, data_10034cb0);

extern "C" bool fn_0216fe74(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
