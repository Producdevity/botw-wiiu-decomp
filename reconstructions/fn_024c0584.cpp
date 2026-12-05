#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b170, data_1048b16c, data_100c7234,
                            Pointer, data_1048b154, data_1048b158, data_100c7224,
                            Pointer, data_10485ed8, data_10486e88, data_100c7214,
                            Pointer, data_10485ed0, data_10486d38, data_100c7204);

extern "C" bool fn_024c0584(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
