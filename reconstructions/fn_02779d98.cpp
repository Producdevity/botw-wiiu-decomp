#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a244, data_1048ccfc, data_1012a6c8,
                            Pointer, data_1048a240, data_1048b98c, data_1012a6b8,
                            Pointer, data_10485ed8, data_10486e88, data_1012a640,
                            Pointer, data_10485ed0, data_10486d38, data_1012a630);

extern "C" bool fn_02779d98(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
