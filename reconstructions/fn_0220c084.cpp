#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10488b48, data_10488b4c, data_10053d60,
                            Pointer, data_10488b30, data_10488b34, data_10053d50,
                            Pointer, data_10487c80, data_10487c84, data_10053d30,
                            Token, data_10485ed4, data_10486d3c, data_10053d20,
                            Token, data_10485ed0, data_10486d38, data_10053d10);

extern "C" bool fn_0220c084(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
