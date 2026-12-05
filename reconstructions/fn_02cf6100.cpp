#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104900b4, data_10491158, data_101dcc90,
                            Pointer, data_1048999c, data_104899a0, data_101dcc80,
                            Pointer, data_10487130, data_10487158, data_101dcc50,
                            Token, data_10485ed4, data_10486d3c, data_101dcc40,
                            Token, data_10485ed0, data_10486d38, data_101dcc30);

extern "C" bool fn_02cf6100(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
