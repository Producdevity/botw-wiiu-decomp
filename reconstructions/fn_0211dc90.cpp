#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487a68, data_10487a6c, data_10026cd0,
                            Pointer, data_10487130, data_10487158, data_10026cc0,
                            Pointer, data_10485ed4, data_10486d3c, data_10026cb0,
                            Pointer, data_10485ed0, data_10486d38, data_10026ca0);

extern "C" bool fn_0211dc90(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
