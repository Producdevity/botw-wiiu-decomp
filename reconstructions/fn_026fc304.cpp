#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b498, data_1048b49c, data_10119e74,
                            Pointer, data_1048b490, data_1048b494, data_10119e54,
                            Pointer, data_10485ed8, data_10486e88, data_10119e44,
                            Pointer, data_10485ed0, data_10486d38, data_10119e34);

extern "C" bool fn_026fc304(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
