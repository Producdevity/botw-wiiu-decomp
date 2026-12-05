#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048e21c, data_1048e220, data_10170394,
                            Pointer, data_1048e214, data_1048e218, data_10170384,
                            Pointer, data_10485ed8, data_10486e88, data_10170374,
                            Pointer, data_10485ed0, data_10486d38, data_10170364);

extern "C" bool fn_0296c3f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
