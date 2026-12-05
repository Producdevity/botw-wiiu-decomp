#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048cf44, data_1048cf48, data_10134830,
                            Pointer, data_1048b200, data_1048cf40, data_101347c0,
                            Pointer, data_104892c8, data_1048b1fc, data_10134780,
                            Token, data_10485ed8, data_10486e88, data_10134770,
                            Token, data_10485ed0, data_10486d38, data_101346f8);

extern "C" bool fn_027dd6b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
