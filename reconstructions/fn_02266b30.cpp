#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104891e4, data_104891e8, data_10066398,
                            Pointer, data_10487d74, data_10487d70, data_10066388,
                            Pointer, data_10485ed4, data_10486d3c, data_10066378,
                            Pointer, data_10485ed0, data_10486d38, data_10066368);

extern "C" bool fn_02266b30(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
