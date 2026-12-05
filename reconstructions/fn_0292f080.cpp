#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048df78, data_1048df74, data_10168d88,
                            Pointer, data_1048cf60, data_1048cf5c, data_10168d78,
                            Pointer, data_10485ed8, data_10486e88, data_10168d68,
                            Pointer, data_10485ed0, data_10486d38, data_10168d58);

extern "C" bool fn_0292f080(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
