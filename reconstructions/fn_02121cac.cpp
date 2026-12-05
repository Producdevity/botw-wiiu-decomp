#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487a88, data_10487a8c, data_10027204,
                            Pointer, data_104879f8, data_104879fc, data_100271f4,
                            Pointer, data_10485ed4, data_10486d3c, data_100271d4,
                            Pointer, data_10485ed0, data_10486d38, data_100271c4);

extern "C" bool fn_02121cac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
