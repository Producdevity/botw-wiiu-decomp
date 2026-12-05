#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d540, data_1048d544, data_10143524,
                            Pointer, data_1048d0d8, data_1048d0dc, data_10143514,
                            Pointer, data_10485ed8, data_10486e88, data_10143504,
                            Pointer, data_10485ed0, data_10486d38, data_101434f4);

extern "C" bool fn_02840aa0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
