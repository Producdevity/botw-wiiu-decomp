#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bfb4, data_1048bfb8, data_100f74bc,
                            Pointer, data_1048bfac, data_1048bfb0, data_100f74ac,
                            Pointer, data_10485ed8, data_10486e88, data_100f749c,
                            Pointer, data_10485ed0, data_10486d38, data_100f748c);

extern "C" bool fn_026160b0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
