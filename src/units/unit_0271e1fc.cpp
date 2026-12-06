#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"
#include "botw/lookup_copy.h"

extern "C" bool fn_0271ceac(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0271b454(void*, const void*);

extern "C" unsigned char data_1011cfc4[];

extern "C" void* fn_0271ceb4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(72);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0271b454(storage, a);
    *(const void**)((char*)storage + 12) = data_1011cfc4;
    *(unsigned*)((char*)storage + 68) = 0;
    return storage;
}

extern "C" void fn_0271b528(void* object, unsigned flags);

extern "C" void fn_0271cf20(void* object, unsigned flags) {
    teardown::destroy<fn_0271b528, 0, 0>(object, flags);
}

extern "C" bool fn_0271d12c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0271d170(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0271d17c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0271d188(void*) { return false; }

extern "C" bool fn_0271d190(void*) { return false; }

extern "C" bool fn_0271d198(void* p) { return true; }

extern "C" bool fn_0271d1a0(void* p) { return false; }

extern "C" bool fn_0271d1a8(void* p) { return false; }

extern "C" bool fn_0271d1b0(void*) { return true; }

extern "C" void fn_0271d1b8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0271d358(const void* object) {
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

extern "C" void* fn_0271d360(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0271d380(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0271d388(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0271d394(const unsigned char*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c8cc, data_1048c8d0, data_1011cf9c, Pointer,
                            data_1048c8c4, data_1048c8c8, data_1011cf8c, Pointer, data_10485ed8,
                            data_10486e88, data_1011cf7c, Pointer, data_10485ed0, data_10486d38,
                            data_1011cf6c);

extern "C" bool fn_0271d39c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0271d534(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0271d588(void* p) { return true; }

typedef int s32;

extern "C" void fn_0271d590(void*, int);

namespace {
struct Object {
    char unknown_0[0xC];
    void* const* vtable;
};
} // namespace

extern "C" void fn_0271df80(void* object) {
    fn_0271d590(object, 1);
    ((s32 (*)(void*, s32))((Object*)object)->vtable[69])(object, 0);
}

extern "C" bool fn_0271e5f4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0271e638(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0271e7ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0271e7b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0271e7c4(void* p) { return false; }

extern "C" bool fn_0271e7cc(void* p) { return false; }

extern "C" bool fn_0271e7d4(void* p) { return true; }

extern "C" bool fn_0271e7dc(void* p) { return false; }

extern "C" bool fn_0271e7e4(void* p) { return false; }

extern "C" bool fn_0271e7ec(void* p) { return true; }

extern "C" int fn_0271eae0(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_0271eae8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0271eb08(void*, const void*) { return false; }

extern "C" void fn_0271eb10(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
