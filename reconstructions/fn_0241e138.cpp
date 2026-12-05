#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048aba0, data_1048ab9c, data_100afcb0,
                            Pointer, data_1048ab98, data_1048ab94, data_100afca0,
                            Pointer, data_10485ed4, data_10486d3c, data_100afc90,
                            Pointer, data_10485ed0, data_10486d38, data_100afc80);

extern "C" bool fn_0241e138(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
