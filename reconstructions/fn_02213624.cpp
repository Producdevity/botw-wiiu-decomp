#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488c28, data_10488c2c, data_10055ee4,
                            Pointer, data_10487c80, data_10487c84, data_10055ed4,
                            Pointer, data_10485ed4, data_10486d3c, data_10055ec4,
                            Pointer, data_10485ed0, data_10486d38, data_10055eb4);

extern "C" bool fn_02213624(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
