#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048c04c, data_1048c050, data_100fa158,
                            Pointer, data_1048bbd8, data_1048bbdc, data_100fa148,
                            Pointer, data_1048b288, data_1048b284, data_100fa138,
                            Token, data_10485ed8, data_10486e88, data_100fa128,
                            Token, data_10485ed0, data_10486d38, data_100fa118);

extern "C" bool fn_026281ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
