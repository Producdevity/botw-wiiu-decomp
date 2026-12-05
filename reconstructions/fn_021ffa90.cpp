#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10488a6c, data_10488a70, data_100513d8,
                            Pointer, data_104888d4, data_104888d8, data_100513c8,
                            Pointer, data_104888cc, data_104888d0, data_100513b8,
                            Token, data_10485ed4, data_10486d3c, data_100513a8,
                            Token, data_10485ed0, data_10486d38, data_10051398);

extern "C" bool fn_021ffa90(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
