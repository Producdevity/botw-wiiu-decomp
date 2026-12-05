#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c2f4, data_1048c2f8, data_10104738,
                            Pointer, data_1048b61c, data_1048b618, data_10104728,
                            Pointer, data_10485ed8, data_10486e88, data_10104718,
                            Pointer, data_10485ed0, data_10486d38, data_10104708);

extern "C" bool fn_02669f48(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
