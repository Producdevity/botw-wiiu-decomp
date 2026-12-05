#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c444, data_1048c448, data_10108298,
                            Pointer, data_1048b288, data_1048b284, data_10108258,
                            Pointer, data_10485ed8, data_10486e88, data_10108248,
                            Pointer, data_10485ed0, data_10486d38, data_10108238);

extern "C" bool fn_02682100(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
