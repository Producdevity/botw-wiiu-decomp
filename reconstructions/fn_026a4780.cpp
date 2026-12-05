#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c53c, data_1048c540, data_1010cf7c,
                            Pointer, data_1048c33c, data_1048c340, data_1010cf6c,
                            Pointer, data_10485ed8, data_10486e88, data_1010cf5c,
                            Pointer, data_10485ed0, data_10486d38, data_1010cf4c);

extern "C" bool fn_026a4780(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
