#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_027fe7bc(void*, const void*);

extern "C" unsigned char data_10143c64[];

extern "C" void* fn_028431d0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    fn_027fe7bc(storage, arg);
    *(const void**)((char*)storage + 12) = data_10143c64;
    *(unsigned*)((char*)storage + 36) = 0;
    *(unsigned*)((char*)storage + 40) = 0;
    *(unsigned*)((char*)storage + 44) = 0;
    *(unsigned*)((char*)storage + 48) = 0;
    return storage;
}

extern "C" void fn_027fe828(void* object, unsigned flags);

extern "C" void fn_02843248(void* object, unsigned flags) {
    teardown::destroy<fn_027fe828, 0, 0>(object, flags);
}

extern "C" unsigned char data_10143c30[];

extern "C" unsigned char data_10143c38[];

extern "C" unsigned char data_10143c40[];

extern "C" unsigned char data_10143c4c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_027fea3c(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" void fn_030ea1f4(void*, void*, void*);

struct Fn028437fcSelf {
    unsigned char unknown_0[36];
    void* params[4];
};

extern "C" void fn_028437fc(Fn028437fcSelf* self) {
    SafeString key;
    SafeString* k = &key;
    fn_027fea3c(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_10143c30;
    if (true) {
        fn_030e9be0(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10143c38;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10143c40;
    }
    if (true) {
        fn_030ea23c(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10143c4c;
    }
    fn_030ea1f4(self, &self->params[3], k);
}

extern "C" bool fn_02843a18(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02843a24(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02843a30(void*) { return false; }

extern "C" bool fn_02843a38(void*) { return false; }

extern "C" bool fn_02843a40(void* p) { return true; }

extern "C" bool fn_02843a48(void* p) { return false; }

extern "C" bool fn_02843a50(void* p) { return false; }

extern "C" bool fn_02843a58(void*) { return true; }

extern "C" void fn_02843a60(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02843a70(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_02843a78(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02843a98(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02843aa0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d5d4, data_1048d5d0, data_10143bb8, Pointer,
                            data_1048d0d8, data_1048d0dc, data_10143ba8, Pointer, data_10485ed8,
                            data_10486e88, data_10143b98, Pointer, data_10485ed0, data_10486d38,
                            data_10143b88);

extern "C" bool fn_02843aac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
