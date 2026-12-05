#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a614, data_1048a618, data_1009e5c4,
                            Pointer, data_10487130, data_10487158, data_1009e5b4,
                            Pointer, data_10485ed4, data_10486d3c, data_1009e5a4,
                            Pointer, data_10485ed0, data_10486d38, data_1009e594);

extern "C" bool fn_023b5110(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
