#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489e24, data_10489e20, data_100863b8,
                            Pointer, data_104881d4, data_104881d0, data_100863a8,
                            Pointer, data_10485ed4, data_10486d3c, data_10086388,
                            Pointer, data_10485ed0, data_10486d38, data_10086378);

extern "C" bool fn_02327e10(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
