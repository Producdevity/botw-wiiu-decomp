#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c778, data_1048c77c, data_1011632c,
                            Pointer, data_1048b490, data_1048b494, data_101162c4,
                            Pointer, data_10485ed8, data_10486e88, data_101162b4,
                            Pointer, data_10485ed0, data_10486d38, data_101162a4);

extern "C" bool fn_026e2894(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
