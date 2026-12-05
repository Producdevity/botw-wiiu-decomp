#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104874a4, data_104874a0, data_10017858,
                            Pointer, data_1048735c, data_10487360, data_10017848,
                            Pointer, data_10485ed4, data_10486d3c, data_10017838,
                            Pointer, data_10485ed0, data_10486d38, data_10017828);

extern "C" bool fn_020c5938(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
