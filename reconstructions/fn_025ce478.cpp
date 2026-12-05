#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bd94, data_1048bd98, data_100ee584,
                            Pointer, data_1048bd84, data_1048bd88, data_100ee574,
                            Pointer, data_10485ed8, data_10486e88, data_100ee564,
                            Pointer, data_10485ed0, data_10486d38, data_100ee554);

extern "C" bool fn_025ce478(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
