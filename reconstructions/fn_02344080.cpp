#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104895cc, data_104895c8, data_1008a654,
                            Pointer, data_10487928, data_10487924, data_1008a644,
                            Pointer, data_10487920, data_1048791c, data_1008a634,
                            Token, data_10485ed4, data_10486d3c, data_1008a624,
                            Token, data_10485ed0, data_10486d38, data_1008a614);

extern "C" bool fn_02344080(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
