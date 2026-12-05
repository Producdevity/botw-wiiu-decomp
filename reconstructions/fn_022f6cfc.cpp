#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489a90, data_10489a94, data_1007c448,
                            Pointer, data_10487388, data_10487384, data_1007c438,
                            Pointer, data_10487130, data_10487158, data_1007c428,
                            Token, data_10485ed4, data_10486d3c, data_1007c418,
                            Token, data_10485ed0, data_10486d38, data_1007c408);

extern "C" bool fn_022f6cfc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
