#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1049282c, data_10492830, data_102cf748,
                            Pointer, data_10485f08, data_1048b0d8, data_102cf738,
                            Pointer, data_10485eec, data_104868ec, data_102cf728,
                            Pointer, data_10485ee8, data_10486a8c, data_102cf718);

extern "C" bool fn_034eb634(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
