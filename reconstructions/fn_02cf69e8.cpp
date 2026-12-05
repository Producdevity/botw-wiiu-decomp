#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104900b8, data_1049115c, data_101dce6c,
                            Pointer, data_1048999c, data_104899a0, data_101dce5c,
                            Pointer, data_10487130, data_10487158, data_101dce4c,
                            Token, data_10485ed4, data_10486d3c, data_101dce3c,
                            Token, data_10485ed0, data_10486d38, data_101dce2c);

extern "C" bool fn_02cf69e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
