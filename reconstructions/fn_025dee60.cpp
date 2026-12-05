#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bdf8, data_1048bdf4, data_100f03d0,
                            Pointer, data_1048bc88, data_1048bc8c, data_100f03c0,
                            Pointer, data_10485ed8, data_10486e88, data_100f03b0,
                            Pointer, data_10485ed0, data_10486d38, data_100f03a0);

extern "C" bool fn_025dee60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
