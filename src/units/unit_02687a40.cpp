#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02682d48(void*, const void*);

extern "C" unsigned char data_101093f8[];

extern "C" void* fn_02686ed0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(440);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02682d48(storage, a);
    *(const void**)((char*)storage + 12) = data_101093f8;
    *(unsigned*)((char*)storage + 432) = 0;
    *(unsigned*)((char*)storage + 436) = 0;
    return storage;
}

extern "C" void fn_02682ef0(void* object, unsigned flags);

extern "C" void fn_02686f40(void* object, unsigned flags) {
    teardown::destroy<fn_02682ef0, 0, 0>(object, flags);
}

extern "C" int fn_02686f94(void* object);

extern "C" void fn_0268722c(void* object);

extern "C" void fn_02683048(void* object, void* other);

extern "C" void fn_026872e8(void* object, void* other) {
    if (fn_02686f94(object) != 0) {
        fn_0268722c(object);
        return;
    }
    fn_02683048(object, other);
}

extern "C" bool fn_02687a94(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_02687ad8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02687c4c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02687c58(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02687c64(void*) { return false; }

extern "C" bool fn_02687c6c(void*) { return false; }

extern "C" bool fn_02687c74(void* p) { return true; }

extern "C" bool fn_02687c7c(void* p) { return false; }

extern "C" bool fn_02687c84(void* p) { return false; }

extern "C" bool fn_02687c8c(void*) { return true; }

extern "C" void fn_02687c94(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02687f80(const void* object) {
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

extern "C" void* fn_02687f88(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02687fa8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02687fb0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
