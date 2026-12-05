#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048de5c, data_1048de60, data_101653e8,
                            Pointer, data_1048de54, data_1048de58, data_101653c8,
                            Pointer, data_10485ed8, data_10486e88, data_101653b8,
                            Pointer, data_10485ed0, data_10486d38, data_101653a8);

extern "C" bool fn_0291dc08(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
