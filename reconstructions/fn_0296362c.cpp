#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048e178, data_1048e17c, data_1016ebc8,
                            Pointer, data_1048c4fc, data_1048c500, data_1016ebb8,
                            Pointer, data_10485ed8, data_10486e88, data_1016eba8,
                            Pointer, data_10485ed0, data_10486d38, data_1016eb98);

extern "C" bool fn_0296362c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
