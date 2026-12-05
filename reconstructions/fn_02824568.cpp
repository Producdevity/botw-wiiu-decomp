#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d390, data_1048d394, data_1013f44c,
                            Pointer, data_1048c690, data_1048c68c, data_1013f43c,
                            Pointer, data_10485ed8, data_10486e88, data_1013f42c,
                            Pointer, data_10485ed0, data_10486d38, data_1013f41c);

extern "C" bool fn_02824568(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
