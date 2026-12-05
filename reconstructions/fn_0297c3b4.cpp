#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048e2d8, data_1048e2dc, data_10173130,
                            Pointer, data_1048e2d0, data_1048e2d4, data_10173120,
                            Pointer, data_10485ed8, data_10486e88, data_10173110,
                            Pointer, data_10485ed0, data_10486d38, data_10173100);

extern "C" bool fn_0297c3b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
