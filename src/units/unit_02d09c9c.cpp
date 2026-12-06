#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02d08e70(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_02d08ec4(void* p) { return true; }

extern "C" void fn_02d08fa0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02d08ff4(void* p) { return true; }

extern "C" void fn_02b3df00(void*);

extern "C" void fn_03467dbc(unsigned char*);

namespace {
typedef unsigned char* (*GetTarget)(void*);
struct Table {
    char unknown_0[0x16C];
    GetTarget getTarget;
};
struct Owner {
    char unknown_0[0xE8];
    Table* table;
};
struct Object {
    void* owner;
    char unknown_4[0x2C];
    int value_30;
};
} // namespace

extern "C" void fn_02d097b8(void* self) {
    void* owner = ((Object*)self)->owner;
    Table* table = ((Owner*)owner)->table;
    GetTarget* slot = &table->getTarget;
    unsigned char* target = (*slot)(owner);
    if (target != 0) {
        fn_03467dbc(target);
        fn_02b3df00(&((Object*)self)->value_30);
        ((Object*)self)->value_30 = 0;
    }
}

extern "C" bool fn_02d09cf0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02d09e40(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02d09e4c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02d09e58(void* p) { return false; }

extern "C" bool fn_02d09e60(void* p) { return false; }

extern "C" bool fn_02d09e68(void* p) { return true; }

extern "C" bool fn_02d09e70(void* p) { return false; }

extern "C" bool fn_02d09e78(void* p) { return false; }

extern "C" bool fn_02d09e80(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02d0a028(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_02d0a030(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02d0a050(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02d0a058(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490210, data_104911b8, data_101dfb3c, Token,
                            data_10485ed8, data_10486e88, data_101dfb2c, Token, data_10485ed0,
                            data_10486d38, data_101dfb1c);

extern "C" bool fn_02d0a064(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
