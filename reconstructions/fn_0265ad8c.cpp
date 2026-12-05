#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048c258, data_1048c25c, data_10102180,
                            Pointer, data_1048c00c, data_1048c010, data_10102170,
                            Pointer, data_1048b5e0, data_1048b5e4, data_10102150,
                            Token, data_10485ed8, data_10486e88, data_10102140,
                            Token, data_10485ed0, data_10486d38, data_10102130);

extern "C" bool fn_0265ad8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
