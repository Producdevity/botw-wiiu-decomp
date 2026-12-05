#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488230, data_1048822c, data_1003ab9c,
                            Pointer, data_10486efc, data_10486f00, data_1003ab8c,
                            Pointer, data_10485ed4, data_10486d3c, data_1003ab6c,
                            Pointer, data_10485ed0, data_10486d38, data_1003ab5c);

extern "C" bool fn_02190530(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
