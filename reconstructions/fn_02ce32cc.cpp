#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490070, data_1049110c, data_101da7c4,
                            Pointer, data_1048999c, data_104899a0, data_101da7b4,
                            Pointer, data_10487130, data_10487158, data_101da7a4,
                            Token, data_10485ed4, data_10486d3c, data_101da794,
                            Token, data_10485ed0, data_10486d38, data_101da784);

extern "C" bool fn_02ce32cc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
