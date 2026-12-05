#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b744, data_1048b748, data_100d86f0,
                            Pointer, data_1048b73c, data_1048b740, data_100d86e0,
                            Pointer, data_10485ed8, data_10486e88, data_100d86d0,
                            Pointer, data_10485ed0, data_10486d38, data_100d86c0);

extern "C" bool fn_02537d94(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
