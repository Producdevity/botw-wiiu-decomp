#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487a08, data_10487a0c, data_10025b60,
                            Pointer, data_10487a00, data_10487a04, data_10025b50,
                            Pointer, data_104879f8, data_104879fc, data_10025b40,
                            Token, data_10485ed4, data_10486d3c, data_10025b30,
                            Token, data_10485ed0, data_10486d38, data_10025b20);

extern "C" bool fn_021183cc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
