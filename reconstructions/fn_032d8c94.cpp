#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104901c4, data_10492d2c, data_102aa110,
                            Pointer, data_104901c0, data_10492d28, data_102aa100,
                            Pointer, data_10485ed8, data_10486e88, data_102aa0f0,
                            Pointer, data_10485ed0, data_10486d38, data_102aa0e0);

extern "C" bool fn_032d8c94(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
