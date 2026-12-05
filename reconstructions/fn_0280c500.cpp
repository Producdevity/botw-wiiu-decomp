#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d0e0, data_1048d0e4, data_1013b730,
                            Pointer, data_1048d0d8, data_1048d0dc, data_1013b720,
                            Pointer, data_10485ed8, data_10486e88, data_1013b710,
                            Pointer, data_10485ed0, data_10486d38, data_1013b700);

extern "C" bool fn_0280c500(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
