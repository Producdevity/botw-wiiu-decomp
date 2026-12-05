#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048c478, data_1048c474, data_10108bc0,
                            Pointer, data_1048c470, data_1048c46c, data_10108bb0,
                            Pointer, data_1048b6fc, data_1048b700, data_10108ba0,
                            Token, data_10485ed8, data_10486e88, data_10108b90,
                            Token, data_10485ed0, data_10486d38, data_10108b80);

extern "C" bool fn_02684df0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
