#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104873c0, data_104873bc, data_10016ff0,
                            Pointer, data_1048735c, data_10487360, data_10016fe0,
                            Pointer, data_10485ed4, data_10486d3c, data_10016fd0,
                            Pointer, data_10485ed0, data_10486d38, data_10016fc0);

extern "C" bool fn_020c28d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
