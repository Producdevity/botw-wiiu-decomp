#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487ed0, data_10487ed4, data_10031b58,
                            Pointer, data_10487388, data_10487384, data_10031b48,
                            Pointer, data_10487130, data_10487158, data_10031b38,
                            Token, data_10485ed4, data_10486d3c, data_10031b28,
                            Token, data_10485ed0, data_10486d38, data_10031b18);

extern "C" bool fn_0215ffc0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
