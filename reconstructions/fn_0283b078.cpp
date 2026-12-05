#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d508, data_1048d50c, data_10142658,
                            Pointer, data_1048d0d8, data_1048d0dc, data_10142648,
                            Pointer, data_10485ed8, data_10486e88, data_10142638,
                            Pointer, data_10485ed0, data_10486d38, data_10142628);

extern "C" bool fn_0283b078(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
