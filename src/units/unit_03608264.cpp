#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/ghs_intrinsics.h"
#include "botw/bounded_record_lookup.h"

typedef int s32;

extern "C" void* fn_03605df8(void*);

namespace {
struct Actor {
    char unknown_0[0xC];
    s32 flags;
};
} // namespace

extern "C" s32 fn_03605e98(void* object) {
    Actor* actor = (Actor*)fn_03605df8(object);
    if (actor != 0 && (actor->flags & 1)) {
        return 1;
    }
    return 0;
}

typedef unsigned char u8;

struct SignedStateBytes;

extern "C" bool fn_03a3e4dc(const SignedStateBytes*);

namespace {
struct StateView {
    unsigned char unknown_0[0x180];
    u8 valid;
};
} // namespace

extern "C" u8 fn_036066a4(struct SignedStateBytes* state) {
    s32 result;

    result = 0;
    if ((((StateView*)state)->valid != 0) && (fn_03a3e4dc(state) != 0)) {
        result = 1;
    }
    return result;
}

extern "C" void fn_036088e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_036088f4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03608a58(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486700, data_10486f80, data_102f908c, Token,
                            data_104866fc, data_10486f7c, data_102f904c, Token, data_104866f8,
                            data_10486f78, data_102f8f84);

extern "C" bool fn_03608a94(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void* fn_03608d0c(void* p) { return (char*)p + 76; }

extern "C" void* fn_03608d14(void* p, unsigned v) {
    *(unsigned*)((char*)p + 12) = v;
    return (char*)p + 4;
}

extern "C" void fn_03608d20(void*, void* q) { *(int*)((char*)q + 0) = 0; }

extern "C" unsigned fn_03608d2c(void* p) { return *(unsigned*)((char*)p + 8); }

typedef void (*Action)(void*, void*);

extern "C" void fn_03608d58(void* p) {
    char* self = (char*)p;
    void* target = *(void**)(self + 8);
    ((Action)(*(void* const* const*)((char*)target + 8))[11])(target, *(void**)(self + 4));
    *(int*)(self + 12) += 1;
}

extern "C" void fn_03608da4(void* p) {
    char* self = (char*)p;
    void* target = *(void**)(self + 8);
    ((Action)(*(void* const* const*)((char*)target + 8))[13])(target, *(void**)(self + 4));
    *(int*)(self + 12) = 0;
    __schedule_barrier();
    *(int*)(self + 8) = 0;
}

extern "C" unsigned int fn_03608ee8(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_03608ef0(const void* owner, unsigned int index) {
    const bounded_record_lookup::RecordTables* tables =
        static_cast<const bounded_record_lookup::RecordTables*>(owner);
    typedef bounded_record_lookup::KeyRecord KeyRecord;
    const bounded_record_lookup::RecordArray<KeyRecord>& array = tables->keys;
    unsigned int offset = array.count;
    unsigned long records = reinterpret_cast<unsigned long>(array.records);
    if (index < offset) {
        offset = index * sizeof(KeyRecord);
        records += offset;
    }
    return reinterpret_cast<const KeyRecord*>(records)->key;
}

extern "C" const void* fn_03608f40(const void* owner, unsigned int index) {
    const bounded_record_lookup::RecordTables* tables =
        static_cast<const bounded_record_lookup::RecordTables*>(owner);
    typedef bounded_record_lookup::ValueRecord ValueRecord;
    const bounded_record_lookup::RecordArray<ValueRecord>& array = tables->values;
    unsigned int offset = array.count;
    unsigned long records = reinterpret_cast<unsigned long>(array.records);
    if (index < offset) {
        offset = index * sizeof(ValueRecord);
        records += offset;
    }
    return reinterpret_cast<const ValueRecord*>(records)->value;
}

extern "C" const float data_102f9518;

extern "C" float fn_03608f60(void* p) { return data_102f9518; }
