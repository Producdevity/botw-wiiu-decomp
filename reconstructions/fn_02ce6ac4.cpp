#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1049007c, data_10491118, data_101dad48,
                            Pointer, data_1048999c, data_104899a0, data_101dad38,
                            Pointer, data_10487130, data_10487158, data_101dad28,
                            Token, data_10485ed4, data_10486d3c, data_101dad18,
                            Token, data_10485ed0, data_10486d38, data_101dad08);

extern "C" bool fn_02ce6ac4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
