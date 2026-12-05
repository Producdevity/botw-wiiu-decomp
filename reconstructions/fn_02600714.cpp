#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048becc, data_1048bed0, data_100f4508,
                            Pointer, data_1048bec4, data_1048bec8, data_100f44f8,
                            Pointer, data_10485ed8, data_10486e88, data_100f44e8,
                            Pointer, data_10485ed0, data_10486d38, data_100f44d8);

extern "C" bool fn_02600714(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
