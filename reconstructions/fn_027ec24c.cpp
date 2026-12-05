#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d078, data_1048d07c, data_10137d04,
                            Pointer, data_1048b1b4, data_1048b1b8, data_10137cf4,
                            Pointer, data_10485ed8, data_10486e88, data_10137ce4,
                            Pointer, data_10485ed0, data_10486d38, data_10137cd4);

extern "C" bool fn_027ec24c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
