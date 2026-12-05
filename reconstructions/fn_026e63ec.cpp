#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c7b4, data_1048c7b8, data_10116fe4,
                            Pointer, data_1048b8fc, data_1048b8f8, data_10116fc4,
                            Pointer, data_10485ed8, data_10486e88, data_10116fb4,
                            Pointer, data_10485ed0, data_10486d38, data_10116fa4);

extern "C" bool fn_026e63ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
