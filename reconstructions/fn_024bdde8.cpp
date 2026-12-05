#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b15c, data_1048b160, data_100c6aa0,
                            Pointer, data_1048b154, data_1048b158, data_100c6a90,
                            Pointer, data_10485ed8, data_10486e88, data_100c6a80,
                            Pointer, data_10485ed0, data_10486d38, data_100c6a70);

extern "C" bool fn_024bdde8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
