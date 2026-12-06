#include "botw/runtime_type_chain.h"

namespace {
struct InferredTable {
    unsigned char unknown_0[576];
    unsigned count;
    char** entries;
};
struct InferredOwner {
    unsigned char unknown_0[120];
    InferredTable* table;
};
struct InferredActor {
    unsigned char unknown_0[924];
    InferredOwner* owner;
};
struct InferredObject {
    unsigned char unknown_0[4];
    InferredActor* actor;
};
} // namespace

extern "C" char* fn_02d43780(void* context) {
    const InferredObject* object = static_cast<const InferredObject*>(context);
    InferredTable* table = object->actor->owner->table;
    char** entry = table->entries;
    if (table->count > 21)
        entry += 21;
    return *entry;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486ffc, data_10491288, data_101e3da0, Token,
                            data_1048651c, data_10486520, data_101e3d90, Token, data_104862b8,
                            data_10486534, data_101e3d70);

extern "C" bool fn_02d44b4c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
