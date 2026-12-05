#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1049005c, data_104910f8, data_101d9f70,
                            Pointer, data_1048999c, data_104899a0, data_101d9f60,
                            Pointer, data_10487130, data_10487158, data_101d9f40,
                            Token, data_10485ed4, data_10486d3c, data_101d9f30,
                            Token, data_10485ed0, data_10486d38, data_101d9f20);

extern "C" bool fn_02ce0960(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
