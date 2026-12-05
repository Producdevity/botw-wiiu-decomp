#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c65c, data_1048c660, data_10152468,
                            Pointer, data_1048b288, data_1048b284, data_10152448,
                            Pointer, data_10485ed8, data_10486e88, data_10152438,
                            Pointer, data_10485ed0, data_10486d38, data_10152428);

extern "C" bool fn_0289e340(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
