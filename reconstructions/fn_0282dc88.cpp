#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d42c, data_1048d428, data_10140524,
                            Pointer, data_1048d2f8, data_1048d2fc, data_101404ac,
                            Pointer, data_10485ed8, data_10486e88, data_1014049c,
                            Pointer, data_10485ed0, data_10486d38, data_1014048c);

extern "C" bool fn_0282dc88(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
