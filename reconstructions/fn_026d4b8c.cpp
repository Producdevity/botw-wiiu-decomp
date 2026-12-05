#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b5d0, data_1048b5d4, data_10113e80,
                            Pointer, data_1048b5c8, data_1048b5cc, data_10113e70,
                            Pointer, data_10485ed8, data_10486e88, data_10113e60,
                            Pointer, data_10485ed0, data_10486d38, data_10113e50);

extern "C" bool fn_026d4b8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
