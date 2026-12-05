#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048abcc, data_1048abd0, data_100b0778,
                            Pointer, data_10487038, data_10487034, data_100b0768,
                            Pointer, data_10485ed4, data_10486d3c, data_100b0758,
                            Pointer, data_10485ed0, data_10486d38, data_100b0748);

extern "C" bool fn_02420f70(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
