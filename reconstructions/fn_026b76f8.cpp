#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c5c4, data_1048c5c0, data_1010fa84,
                            Pointer, data_1048b2b4, data_1048b2b8, data_1010fa74,
                            Pointer, data_10485ed8, data_10486e88, data_1010fa64,
                            Pointer, data_10485ed0, data_10486d38, data_1010fa54);

extern "C" bool fn_026b76f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
