#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048795c, data_10487960, data_100a9dd8,
                            Pointer, data_10487388, data_10487384, data_100a9dc8,
                            Pointer, data_10487130, data_10487158, data_100a9db8,
                            Token, data_10485ed4, data_10486d3c, data_100a9da8,
                            Token, data_10485ed0, data_10486d38, data_100a9d98);

extern "C" bool fn_023fe754(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
