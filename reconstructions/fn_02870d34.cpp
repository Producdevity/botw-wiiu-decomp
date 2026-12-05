#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d7a8, data_1048d7ac, data_1014a46c,
                            Pointer, data_1048d718, data_1048d71c, data_1014a45c,
                            Pointer, data_10485ed8, data_10486e88, data_1014a44c,
                            Pointer, data_10485ed0, data_10486d38, data_1014a43c);

extern "C" bool fn_02870d34(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
