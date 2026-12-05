#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487a90, data_10487a94, data_100273bc,
                            Pointer, data_104879f8, data_104879fc, data_100273ac,
                            Pointer, data_10485ed4, data_10486d3c, data_1002738c,
                            Pointer, data_10485ed0, data_10486d38, data_1002737c);

extern "C" bool fn_021223e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
