#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b5c0, data_1048b5c4, data_100d3778,
                            Pointer, data_1048b288, data_1048b284, data_100d3758,
                            Pointer, data_10485ed8, data_10486e88, data_100d3748,
                            Pointer, data_10485ed0, data_10486d38, data_100d3738);

extern "C" bool fn_0250daf8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
