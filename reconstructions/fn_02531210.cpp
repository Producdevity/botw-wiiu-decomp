#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b708, data_1048b704, data_100d7528,
                            Pointer, data_1048b3d8, data_1048b3dc, data_100d7518,
                            Pointer, data_10485ed8, data_10486e88, data_100d7508,
                            Pointer, data_10485ed0, data_10486d38, data_100d74f8);

extern "C" bool fn_02531210(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
