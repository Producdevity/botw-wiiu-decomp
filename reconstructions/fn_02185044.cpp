#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488170, data_10488174, data_10038dfc,
                            Pointer, data_10488168, data_1048816c, data_10038dec,
                            Pointer, data_10485ed4, data_10486d3c, data_10038db4,
                            Pointer, data_10485ed0, data_10486d38, data_10038da4);

extern "C" bool fn_02185044(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
