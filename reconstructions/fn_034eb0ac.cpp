#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10493c14, data_10493f8c, data_102cf688,
                            Pointer, data_10485f08, data_1048b0d8, data_102cf678,
                            Pointer, data_10485eec, data_104868ec, data_102cf668,
                            Pointer, data_10485ee8, data_10486a8c, data_102cf658);

extern "C" bool fn_034eb0ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
