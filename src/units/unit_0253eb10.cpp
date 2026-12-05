#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0327a614(void*, const void*);

extern "C" unsigned char data_100d9cec[];

extern "C" void* fn_0253dd60(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(176);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0327a614(storage, a);
    *(const void**)((char*)storage + 12) = data_100d9cec;
    *(unsigned char*)((char*)storage + 168) = 0;
    *(unsigned*)((char*)storage + 172) = -1;
    return storage;
}

extern "C" void fn_0327a840(void* object, unsigned flags);

extern "C" void fn_0253ddd4(void* object, unsigned flags) {
    teardown::destroy<fn_0327a840, 0, 0>(object, flags);
}

extern "C" void fn_0253de78(void*);

extern "C" void fn_0253e2b8(void*);

extern "C" void fn_0253e3e4(void*);

extern "C" void fn_0327d5ac(void*);

extern "C" void fn_0253e4a8(void* object) {
    fn_0327d5ac(object);
    fn_0253de78(object);
    fn_0253e2b8(object);
    fn_0253e3e4(object);
}

extern "C" bool fn_0253ed38(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0253ed44(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0253ed50(void*) { return false; }

extern "C" bool fn_0253ed58(void*) { return false; }

extern "C" bool fn_0253ed60(void* p) { return true; }

extern "C" bool fn_0253ed68(void* p) { return false; }

extern "C" bool fn_0253ed70(void*) { return true; }

extern "C" void fn_0253ed78(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0253ed88(const void* object) {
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

extern "C" void* fn_0253ed90(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0253edb0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0253edb8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0253edc4(const unsigned char*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b7c0, data_1048b7c4, data_100d9c40, Pointer,
                            data_1048b520, data_1048b524, data_100d9c30, Pointer, data_10485ed8,
                            data_10486e88, data_100d9c20, Pointer, data_10485ed0, data_10486d38,
                            data_100d9c10);

extern "C" bool fn_0253ede0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
