#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c07c, data_1048c080, data_100fa8f8,
                            Pointer, data_1048c074, data_1048c078, data_100fa8e8,
                            Pointer, data_10485ed8, data_10486e88, data_100fa8d8,
                            Pointer, data_10485ed0, data_10486d38, data_100fa8c8);

extern "C" bool fn_026296a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
