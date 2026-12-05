#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048da70, data_1048da74, data_101534dc,
                            Pointer, data_1048b490, data_1048b494, data_101534cc,
                            Pointer, data_10485ed8, data_10486e88, data_101534bc,
                            Pointer, data_10485ed0, data_10486d38, data_101534ac);

extern "C" bool fn_028a2c2c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
