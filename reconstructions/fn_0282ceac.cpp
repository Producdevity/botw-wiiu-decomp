#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d420, data_1048d424, data_10140268,
                            Pointer, data_1048d2f8, data_1048d2fc, data_101401e0,
                            Pointer, data_10485ed8, data_10486e88, data_101401d0,
                            Pointer, data_10485ed0, data_10486d38, data_101401c0);

extern "C" bool fn_0282ceac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
