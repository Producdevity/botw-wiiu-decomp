#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490170, data_1049064c, data_101bdfac,
                            Pointer, data_1049016c, data_10490644, data_101bdf9c,
                            Pointer, data_10490160, data_10490638, data_101bdf8c,
                            Token, data_10485ed8, data_10486e88, data_101bdf7c,
                            Token, data_10485ed0, data_10486d38, data_101bdf6c);

extern "C" bool fn_02bfe6d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
