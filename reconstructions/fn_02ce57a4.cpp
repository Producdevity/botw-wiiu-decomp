#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490078, data_10491114, data_101dab9c,
                            Pointer, data_1048999c, data_104899a0, data_101dab8c,
                            Pointer, data_10487130, data_10487158, data_101dab7c,
                            Token, data_10485ed4, data_10486d3c, data_101dab6c,
                            Token, data_10485ed0, data_10486d38, data_101dab5c);

extern "C" bool fn_02ce57a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
