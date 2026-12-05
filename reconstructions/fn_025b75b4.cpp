#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bd20, data_1048bd24, data_100ec088,
                            Pointer, data_1048bd18, data_1048bd1c, data_100ec040,
                            Pointer, data_10485ed8, data_10486e88, data_100ec030,
                            Pointer, data_10485ed0, data_10486d38, data_100ec020);

extern "C" bool fn_025b75b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
