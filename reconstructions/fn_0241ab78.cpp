#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489014, data_10489018, data_100af034,
                            Pointer, data_1048900c, data_10489010, data_100af024,
                            Pointer, data_10485ed4, data_10486d3c, data_100af014,
                            Pointer, data_10485ed0, data_10486d38, data_100af004);

extern "C" bool fn_0241ab78(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
