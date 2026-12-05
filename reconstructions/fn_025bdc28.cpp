#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bd58, data_1048bd54, data_100ecd28,
                            Pointer, data_1048b288, data_1048b284, data_100ecd08,
                            Pointer, data_10485ed8, data_10486e88, data_100eccf8,
                            Pointer, data_10485ed0, data_10486d38, data_100ecce8);

extern "C" bool fn_025bdc28(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
