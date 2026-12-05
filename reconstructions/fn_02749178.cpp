#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cb24, data_1048cb28, data_101231b8,
                            Pointer, data_1048bd84, data_1048bd88, data_10123198,
                            Pointer, data_10485ed8, data_10486e88, data_10123188,
                            Pointer, data_10485ed0, data_10486d38, data_10123178);

extern "C" bool fn_02749178(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
