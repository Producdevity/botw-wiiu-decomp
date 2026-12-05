#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a60c, data_1048a610, data_1009e44c,
                            Pointer, data_10487130, data_10487158, data_1009e43c,
                            Pointer, data_10485ed4, data_10486d3c, data_1009e42c,
                            Pointer, data_10485ed0, data_10486d38, data_1009e41c);

extern "C" bool fn_023b4d30(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
