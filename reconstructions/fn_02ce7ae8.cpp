#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490080, data_10491124, data_101daf5c,
                            Pointer, data_1048999c, data_104899a0, data_101daf4c,
                            Pointer, data_10487130, data_10487158, data_101daf2c,
                            Token, data_10485ed4, data_10486d3c, data_101daf1c,
                            Token, data_10485ed0, data_10486d38, data_101daf0c);

extern "C" bool fn_02ce7ae8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
