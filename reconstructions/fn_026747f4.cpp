#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048b4a0, data_1048b4a4, data_10105fa8,
                            Pointer, data_1048b498, data_1048b49c, data_10105f98,
                            Pointer, data_1048b490, data_1048b494, data_10105f78,
                            Token, data_10485ed8, data_10486e88, data_10105f68,
                            Token, data_10485ed0, data_10486d38, data_10105f58);

extern "C" bool fn_026747f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
