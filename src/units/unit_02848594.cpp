#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028474a0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void fn_028475dc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

typedef int s32;

struct FieldOwner;

extern "C" void* fn_0314dae8(const FieldOwner*);

extern "C" int fn_033aafe8(void*, void*);

namespace {
struct Object {
    void* owner;
    unsigned char unknown_4[0x2C];
    s32 fieldOwner;
    void* fields;
};
} // namespace

extern "C" void fn_02847630(void* object_ptr) {
    Object* object = (Object*)object_ptr;
    s32 fieldOwner = fn_033aafe8(object->owner, 0);
    object->fieldOwner = fieldOwner;
    if (fieldOwner != 0) {
        object->fields = fn_0314dae8((struct FieldOwner*)fieldOwner);
    }
}

extern "C" bool fn_02847678(void* p) { return true; }

extern "C" unsigned char data_10144550[];

extern "C" unsigned char data_10144540[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02848520(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10144550;
        fn_030e9aa8(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10144540;
    }
    fn_030e9aa8(self, (char*)self + 40, &key);
}

extern "C" bool fn_028486e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028486ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028486f8(void* p) { return false; }

extern "C" bool fn_02848700(void* p) { return false; }

extern "C" bool fn_02848708(void* p) { return true; }

extern "C" bool fn_02848710(void* p) { return false; }

extern "C" bool fn_02848718(void* p) { return false; }

extern "C" bool fn_02848720(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02848738(const void* object) {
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

extern "C" void* fn_02848740(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02848760(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02848768(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d600, data_1048d604, data_101444c8, Token,
                            data_10485ed8, data_10486e88, data_101444b8, Token, data_10485ed0,
                            data_10486d38, data_101444a8);

extern "C" bool fn_02848774(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
