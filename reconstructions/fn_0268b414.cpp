#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c4a4, data_1048c4a8, data_10109a6c,
                            Pointer, data_1048b288, data_1048b284, data_10109a34,
                            Pointer, data_10485ed8, data_10486e88, data_10109a24,
                            Pointer, data_10485ed0, data_10486d38, data_10109a14);

extern "C" bool fn_0268b414(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
