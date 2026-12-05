#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104900d8, data_1049117c, data_101ddc2c,
                            Pointer, data_1048999c, data_104899a0, data_101ddc1c,
                            Pointer, data_10487130, data_10487158, data_101ddc0c,
                            Token, data_10485ed4, data_10486d3c, data_101ddbfc,
                            Token, data_10485ed0, data_10486d38, data_101ddbec);

extern "C" bool fn_02cfc3b0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
