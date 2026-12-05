#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490174, data_10490648, data_101bda70,
                            Pointer, data_1049016c, data_10490644, data_101bda60,
                            Pointer, data_10490160, data_10490638, data_101bda50,
                            Token, data_10485ed8, data_10486e88, data_101bda40,
                            Token, data_10485ed0, data_10486d38, data_101bda30);

extern "C" bool fn_02bfcfe8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
