#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d930, data_1048d934, data_1014f8ec,
                            Pointer, data_1048c0f4, data_1048c0f8, data_1014f8dc,
                            Pointer, data_10485ed8, data_10486e88, data_1014f8cc,
                            Pointer, data_10485ed0, data_10486d38, data_1014f8bc);

extern "C" bool fn_028914f0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
