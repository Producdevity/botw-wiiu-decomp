#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488be8, data_10488bec, data_10055470,
                            Pointer, data_10487c80, data_10487c84, data_10055460,
                            Pointer, data_10485ed4, data_10486d3c, data_10055450,
                            Pointer, data_10485ed0, data_10486d38, data_10055440);

extern "C" bool fn_02211348(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
