#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487468, data_1048746c, data_1006beb8,
                            Pointer, data_10487388, data_10487384, data_1006bea8,
                            Pointer, data_10487130, data_10487158, data_1006be98,
                            Token, data_10485ed4, data_10486d3c, data_1006be88,
                            Token, data_10485ed0, data_10486d38, data_1006be78);

extern "C" bool fn_022811e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
