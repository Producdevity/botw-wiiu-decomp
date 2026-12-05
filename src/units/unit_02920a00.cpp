#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10165dd0[];

extern "C" void* fn_02920818(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10165dd0;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02920884(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_029208d8(void*, void*) { return true; }

namespace {
struct Vec3 {
    float x;
    float y;
    float z;
};
} // namespace

struct Base;

extern "C" const unsigned char* fn_0294e940(void*);

extern "C" void fn_029208e0(struct Base** holder, void* out) {
    const Vec3* source = (const Vec3*)fn_0294e940(*holder);
    Vec3* dest = (Vec3*)out;
    dest->x = source->x;
    dest->y = source->y;
    dest->z = source->z;
}

extern "C" void fn_029209bc(void*) {}

extern "C" unsigned char data_10165dc0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_029209c0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10165dc0;
    }
    fn_030e9be0(self, (char*)self + 32, &key);
}

extern "C" bool fn_02920a54(void*) { return false; }

extern "C" bool fn_02920a5c(void*) { return false; }

extern "C" bool fn_02920a64(void* p) { return true; }

extern "C" bool fn_02920a6c(void* p) { return false; }

extern "C" bool fn_02920a74(void* p) { return false; }

extern "C" bool fn_02920a7c(void*) { return true; }

extern "C" void fn_02920a84(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02920a94(const void* object) {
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

extern "C" void* fn_02920a9c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02920abc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02920ac4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048de84, data_1048de88, data_10165da0, Token,
                            data_10485ed8, data_10486e88, data_10165d90, Token, data_10485ed0,
                            data_10486d38, data_10165d80);

extern "C" bool fn_02920ad0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
