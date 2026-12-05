#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d31c, data_1048d318, data_1013cdb4,
                            Pointer, data_1048d0d8, data_1048d0dc, data_1013cd44,
                            Pointer, data_10485ed8, data_10486e88, data_1013cd34,
                            Pointer, data_10485ed0, data_10486d38, data_1013cd24);

extern "C" bool fn_02814a40(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
