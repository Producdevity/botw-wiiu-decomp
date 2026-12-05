#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10490214, data_10490518, data_101e3f38,
                            Pointer, data_10486254, data_10486510, data_101e3f28,
                            Pointer, data_1048624c, data_104864ac, data_101e3f18,
                            Pointer, data_1048623c, data_104864a8, data_101e3ed0);

extern "C" bool fn_02d45fe0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
