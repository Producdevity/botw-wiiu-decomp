#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048dae8, data_1048daec, data_101553d8,
                            Pointer, data_1048dae0, data_1048dae4, data_101553b8,
                            Pointer, data_10485ed8, data_10486e88, data_101553a8,
                            Pointer, data_10485ed0, data_10486d38, data_10155398);

extern "C" bool fn_028b14c0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
