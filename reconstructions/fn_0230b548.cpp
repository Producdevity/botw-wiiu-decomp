#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487580, data_10487584, data_10081440,
                            Pointer, data_10487578, data_1048757c, data_10081430,
                            Pointer, data_10487130, data_10487158, data_10081420,
                            Token, data_10485ed4, data_10486d3c, data_10081410,
                            Token, data_10485ed0, data_10486d38, data_10081400);

extern "C" bool fn_0230b548(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
