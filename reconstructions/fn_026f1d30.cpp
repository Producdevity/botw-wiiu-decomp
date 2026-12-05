#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c818, data_1048c814, data_10118f0c,
                            Pointer, data_1048b260, data_1048b25c, data_10118efc,
                            Pointer, data_10485ed8, data_10486e88, data_10118eec,
                            Pointer, data_10485ed0, data_10486d38, data_10118edc);

extern "C" bool fn_026f1d30(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
