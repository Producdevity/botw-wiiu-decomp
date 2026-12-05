#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c0dc, data_1048c0e0, data_100fc408,
                            Pointer, data_1048c0d0, data_1048c0cc, data_100fc3f8,
                            Pointer, data_10485ed8, data_10486e88, data_100fc3e8,
                            Pointer, data_10485ed0, data_10486d38, data_100fc3d8);

extern "C" bool fn_02636688(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
