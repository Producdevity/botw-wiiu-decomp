#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b834, data_1048b830, data_100dae28,
                            Pointer, data_1048b82c, data_1048b828, data_100dae18,
                            Pointer, data_10485ed8, data_10486e88, data_100dae08,
                            Pointer, data_10485ed0, data_10486d38, data_100dadf8);

extern "C" bool fn_025449a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
