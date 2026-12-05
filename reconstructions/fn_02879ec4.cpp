#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d808, data_1048d80c, data_1014bf38,
                            Pointer, data_1048b1a4, data_1048b1a8, data_1014bf18,
                            Pointer, data_10485ed8, data_10486e88, data_1014bf08,
                            Pointer, data_10485ed0, data_10486d38, data_1014bef8);

extern "C" bool fn_02879ec4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
