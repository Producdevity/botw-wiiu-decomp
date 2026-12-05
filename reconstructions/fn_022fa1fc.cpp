#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487160, data_1048715c, data_1007ccc8,
                            Pointer, data_10487130, data_10487158, data_1007ccb8,
                            Pointer, data_10485ed4, data_10486d3c, data_1007cca8,
                            Pointer, data_10485ed0, data_10486d38, data_1007cc98);

extern "C" bool fn_022fa1fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
