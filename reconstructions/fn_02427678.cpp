#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048ac5c, data_1048ac60, data_100b1b04,
                            Pointer, data_10487104, data_10487108, data_100b1af4,
                            Pointer, data_10485ed4, data_10486d3c, data_100b1ad4,
                            Pointer, data_10485ed0, data_10486d38, data_100b1ac4);

extern "C" bool fn_02427678(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
