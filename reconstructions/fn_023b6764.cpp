#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048a650, data_1048a64c, data_1009eb60,
                            Pointer, data_10487160, data_1048715c, data_1009eb50,
                            Pointer, data_10487130, data_10487158, data_1009eb40,
                            Token, data_10485ed4, data_10486d3c, data_1009eb30,
                            Token, data_10485ed0, data_10486d38, data_1009eb20);

extern "C" bool fn_023b6764(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
