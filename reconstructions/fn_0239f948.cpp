#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a484, data_1048a488, data_10099ed8,
                            Pointer, data_10486d78, data_10486e2c, data_10099ec8,
                            Pointer, data_10485ed4, data_10486d3c, data_10099eb8,
                            Pointer, data_10485ed0, data_10486d38, data_10099ea8);

extern "C" bool fn_0239f948(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
