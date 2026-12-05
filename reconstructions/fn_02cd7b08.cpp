#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490030, data_104910cc, data_101d8c84,
                            Pointer, data_1048999c, data_104899a0, data_101d8c74,
                            Pointer, data_10487130, data_10487158, data_101d8c64,
                            Token, data_10485ed4, data_10486d3c, data_101d8c54,
                            Token, data_10485ed0, data_10486d38, data_101d8c44);

extern "C" bool fn_02cd7b08(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
