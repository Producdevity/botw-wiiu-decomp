#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cb0c, data_1048cb10, data_101229dc,
                            Pointer, data_1048cb08, data_1048cb04, data_101229cc,
                            Pointer, data_10485ed8, data_10486e88, data_101229bc,
                            Pointer, data_10485ed0, data_10486d38, data_101229ac);

extern "C" bool fn_02747100(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
