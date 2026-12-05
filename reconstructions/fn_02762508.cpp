#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cc40, data_1048cc44, data_10127580,
                            Pointer, data_1048cc30, data_1048cc34, data_10127570,
                            Pointer, data_10485ed8, data_10486e88, data_10127560,
                            Pointer, data_10485ed0, data_10486d38, data_10127550);

extern "C" bool fn_02762508(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
