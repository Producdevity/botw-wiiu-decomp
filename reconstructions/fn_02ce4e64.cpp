#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490074, data_10491110, data_101da960,
                            Pointer, data_1048999c, data_104899a0, data_101da950,
                            Pointer, data_10487130, data_10487158, data_101da940,
                            Token, data_10485ed4, data_10486d3c, data_101da930,
                            Token, data_10485ed0, data_10486d38, data_101da920);

extern "C" bool fn_02ce4e64(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
