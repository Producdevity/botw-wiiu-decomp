#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487854, data_10487858, data_10021240,
                            Pointer, data_1048784c, data_10487850, data_10021230,
                            Pointer, data_10485ed4, data_10486d3c, data_10021210,
                            Pointer, data_10485ed0, data_10486d38, data_10021200);

extern "C" bool fn_021015fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
