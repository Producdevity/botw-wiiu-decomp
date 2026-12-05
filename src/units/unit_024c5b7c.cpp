#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025a0360(void*, const void*);

extern "C" unsigned char data_100c826c[];

extern "C" void* fn_024c57a8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(64);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_025a0360(storage, a);
    *(const void**)((char*)storage + 12) = data_100c826c;
    *(unsigned*)((char*)storage + 60) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024c5814(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_024c5868(void*, void*) { return true; }

extern "C" void fn_025a1fcc(void* object);

extern "C" void fn_025a1ce8(void* object, void* context);

extern "C" void fn_024c5870(void* object, void* other) {
    fn_025a1fcc(object);
    fn_025a1ce8(object, other);
}

typedef int s32;

struct EnemyDefaultReaction;

extern "C" void fn_025a1c34(EnemyDefaultReaction*);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100c822c;

extern "C" void fn_024c58bc(void* object) {
    struct {
        const void* string;
        const void* vtable;
    } name;

    fn_025a1c34((EnemyDefaultReaction*)object);
    name.vtable = &data_10263910;
    name.string = &data_100c822c;
    fn_030ea284(object, (char*)object + 0x3C, &name.string);
}

extern "C" bool fn_024c5bd0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024c5bdc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024c5be8(void*) { return false; }

extern "C" bool fn_024c5bf0(void*) { return false; }

extern "C" bool fn_024c5bf8(void* p) { return true; }

extern "C" bool fn_024c5c00(void* p) { return false; }

extern "C" bool fn_024c5c08(void* p) { return false; }

extern "C" bool fn_024c5c10(void*) { return true; }

extern "C" void fn_024c5c18(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_024c5c28(const void* object) {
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

extern "C" void* fn_024c5c30(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024c5c50(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024c5c58(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_024c5c64(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b1dc, data_1048b1e0, data_100c820c, Pointer,
                            data_1048b1d4, data_1048b1d8, data_100c81fc, Pointer, data_10485ed8,
                            data_10486e88, data_100c81ec, Pointer, data_10485ed0, data_10486d38,
                            data_100c81dc);

extern "C" bool fn_024c5c6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
