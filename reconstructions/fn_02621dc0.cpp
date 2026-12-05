#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c028, data_1048c024, data_100f9408,
                            Pointer, data_1048bda4, data_1048bda8, data_100f93f8,
                            Pointer, data_10485ed8, data_10486e88, data_100f93e8,
                            Pointer, data_10485ed0, data_10486d38, data_100f93d8);

extern "C" bool fn_02621dc0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
