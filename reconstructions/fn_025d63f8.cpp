#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bde0, data_1048bddc, data_100ef810,
                            Pointer, data_1048b288, data_1048b284, data_100ef800,
                            Pointer, data_10485ed8, data_10486e88, data_100ef7f0,
                            Pointer, data_10485ed0, data_10486d38, data_100ef7e0);

extern "C" bool fn_025d63f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
