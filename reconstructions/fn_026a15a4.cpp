#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c514, data_1048c518, data_1010c790,
                            Pointer, data_1048c33c, data_1048c340, data_1010c780,
                            Pointer, data_10485ed8, data_10486e88, data_1010c770,
                            Pointer, data_10485ed0, data_10486d38, data_1010c760);

extern "C" bool fn_026a15a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
