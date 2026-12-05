#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048dc58, data_1048dc5c, data_1015e104,
                            Pointer, data_1048dc38, data_1048dc3c, data_1015e014,
                            Pointer, data_10485ed8, data_10486e88, data_1015e004,
                            Pointer, data_10485ed0, data_10486d38, data_1015dff4);

extern "C" bool fn_028f9514(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
