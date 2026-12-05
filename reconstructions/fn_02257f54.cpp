#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104890b8, data_104890bc, data_10063428,
                            Pointer, data_10487388, data_10487384, data_10063418,
                            Pointer, data_10487130, data_10487158, data_10063408,
                            Token, data_10485ed4, data_10486d3c, data_100633f8,
                            Token, data_10485ed0, data_10486d38, data_100633e8);

extern "C" bool fn_02257f54(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
