#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c5e4, data_1048c5e8, data_101105c8,
                            Pointer, data_1048c5dc, data_1048c5e0, data_101105a8,
                            Pointer, data_10485ed8, data_10486e88, data_10110598,
                            Pointer, data_10485ed0, data_10486d38, data_10110588);

extern "C" bool fn_026c0928(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
