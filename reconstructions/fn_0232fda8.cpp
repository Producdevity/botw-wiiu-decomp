#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489e44, data_10489e40, data_10086b24,
                            Pointer, data_104881d4, data_104881d0, data_10086af4,
                            Pointer, data_10485ed4, data_10486d3c, data_10086ad4,
                            Pointer, data_10485ed0, data_10486d38, data_10086a5c);

extern "C" bool fn_0232fda8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
