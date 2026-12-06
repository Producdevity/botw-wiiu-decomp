#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02945d38(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02945d8c(void* p) { return true; }

typedef int s32;

extern "C" int fn_02945d94(void*);

extern "C" void fn_0383e968(void*, int, int, int);

extern "C" s32 data_1016c8e4;

extern "C" void fn_02945d9c(void* handle) {
    void** object = (void**)handle;
    if (fn_02945d94(object) != 0) {
        fn_0383e968(*object, (s32)&data_1016c8e4, 2, 0);
    }
}

namespace {
struct Owner {
    char unknown_0[0x330];
    void* component;
};
} // namespace

extern "C" void fn_02945d9c(void*);

extern "C" void fn_02c1a484(void*);

extern "C" void fn_0339a0c4(void*);

extern "C" void fn_03985a50(void*, int, void*);

extern "C" void fn_02945de8(void** object) {
    fn_03985a50(((Owner*)*object)->component, 1, 0);
    fn_02c1a484(*object);
    fn_0339a0c4(*object);
    fn_02945d9c(object);
}

extern "C" s32 data_1016c908;

extern "C" void fn_02945fe8(void** object) {
    if (fn_02945d94(object) != 0) {
        fn_0383e968(*object, (s32)&data_1016c908, 2, 0);
    }
}

namespace {
struct Object {
    char unknown_0[0xF4];
    void* child;
    char unknown_f8[0x238];
    void* component;
};
} // namespace

extern "C" void fn_02945e7c(void*);

extern "C" void fn_02945fe8(void**);

extern "C" void fn_02c1a5fc(void*);

extern "C" void fn_0339a080(void*);

extern "C" void fn_03485f68(void*);

extern "C" void fn_03796ed8(void*);

extern "C" void fn_0383eb7c(void*, int);

extern "C" void fn_02946034(void** object) {
    fn_02945e7c(object);
    fn_0383eb7c(*object, 2);
    fn_02945fe8(object);
    fn_03796ed8(*object);
    fn_03985a50(((Object*)*object)->component, 0, 0);
    void* child = ((Object*)*object)->child;
    if (child != 0) {
        fn_03485f68(((Object*)*object)->child);
    }
    fn_02c1a5fc(*object);
    fn_0339a080(*object);
}

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_1016c93c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02946384(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016c93c;
    }
    fn_030e9be0(self, (char*)self + 32, &key);
}

extern "C" bool fn_02946418(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02946424(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02946430(void* p) { return false; }

extern "C" bool fn_02946438(void* p) { return false; }

extern "C" bool fn_02946440(void* p) { return true; }

extern "C" bool fn_02946448(void* p) { return false; }

extern "C" bool fn_02946450(void* p) { return false; }

extern "C" bool fn_02946458(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02946470(const void* object) {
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

extern "C" void* fn_02946478(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02946498(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029464a0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e0f8, data_1048e0fc, data_1016c8c0, Token,
                            data_10485ed8, data_10486e88, data_1016c8b0, Token, data_10485ed0,
                            data_10486d38, data_1016c8a0);

extern "C" bool fn_029464ac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
