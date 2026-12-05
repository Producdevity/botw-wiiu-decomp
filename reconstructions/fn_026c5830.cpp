#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c624, data_1048c628, data_101116c0,
                            Pointer, data_1048b5e0, data_1048b5e4, data_101116a0,
                            Pointer, data_10485ed8, data_10486e88, data_10111690,
                            Pointer, data_10485ed0, data_10486d38, data_10111680);

extern "C" bool fn_026c5830(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
