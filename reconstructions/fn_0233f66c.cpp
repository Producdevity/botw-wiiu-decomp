#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489f04, data_10489f08, data_10088f90,
                            Pointer, data_10487868, data_10487864, data_10088f80,
                            Pointer, data_1048784c, data_10487850, data_10088f70,
                            Token, data_10485ed4, data_10486d3c, data_10088f60,
                            Token, data_10485ed0, data_10486d38, data_10088f50);

extern "C" bool fn_0233f66c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
