#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ffac, data_1049104c, data_101d4044,
                            Pointer, data_1048999c, data_104899a0, data_101d4034,
                            Pointer, data_10487130, data_10487158, data_101d4024,
                            Token, data_10485ed4, data_10486d3c, data_101d4014,
                            Token, data_10485ed0, data_10486d38, data_101d4004);

extern "C" bool fn_02cafe74(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
