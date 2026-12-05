#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048fff4, data_10491094, data_101d716c,
                            Pointer, data_1048999c, data_104899a0, data_101d715c,
                            Pointer, data_10487130, data_10487158, data_101d713c,
                            Token, data_10485ed4, data_10486d3c, data_101d712c,
                            Token, data_10485ed0, data_10486d38, data_101d711c);

extern "C" bool fn_02ccb9ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
