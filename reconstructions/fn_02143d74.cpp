#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487c7c, data_10487c78, data_1002be60,
                            Pointer, data_10487388, data_10487384, data_1002be50,
                            Pointer, data_10487130, data_10487158, data_1002be40,
                            Token, data_10485ed4, data_10486d3c, data_1002be30,
                            Token, data_10485ed0, data_10486d38, data_1002be20);

extern "C" bool fn_02143d74(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
