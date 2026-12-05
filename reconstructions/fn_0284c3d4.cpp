#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c368, data_1048c36c, data_10144ff4,
                            Pointer, data_10486e8c, data_10486e90, data_10144fe4,
                            Pointer, data_10485ed8, data_10486e88, data_10144fd4,
                            Pointer, data_10485ed0, data_10486d38, data_10144fc4);

extern "C" bool fn_0284c3d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
