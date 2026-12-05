#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d408, data_1048d404, data_1013faf0,
                            Pointer, data_1048d0d8, data_1048d0dc, data_1013fa48,
                            Pointer, data_10485ed8, data_10486e88, data_1013fa38,
                            Pointer, data_10485ed0, data_10486d38, data_1013fa28);

extern "C" bool fn_0282ad7c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
