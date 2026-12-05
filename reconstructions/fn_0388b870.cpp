#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10492838, data_104928c4, data_1032d0c0,
                            Pointer, data_10485f08, data_1048b0d8, data_1032d0b0,
                            Pointer, data_10485eec, data_104868ec, data_1032d070,
                            Pointer, data_10485ee8, data_10486a8c, data_1032cff8);

extern "C" bool fn_0388b870(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
