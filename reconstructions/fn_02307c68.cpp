#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489128, data_1048912c, data_1007ff1c,
                            Pointer, data_10487130, data_10487158, data_1007ff0c,
                            Pointer, data_10485ed4, data_10486d3c, data_1007fefc,
                            Pointer, data_10485ed0, data_10486d38, data_1007feec);

extern "C" bool fn_02307c68(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
