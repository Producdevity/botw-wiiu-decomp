#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0280c360(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_027fe7bc(void*, const void*);

extern "C" unsigned char data_1013b748[];

extern "C" void* fn_0280c368(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_027fe7bc(storage, arg);
    *(const void**)((char*)storage + 12) = data_1013b748;
    return storage;
}

extern "C" void fn_027fe828(void* object, unsigned flags);

extern "C" void fn_0280c3cc(void* object, unsigned flags) {
    teardown::destroy<fn_027fe828, 0, 0>(object, flags);
}

extern "C" int fn_027fea28();

extern "C" int fn_0280c420() { return fn_027fea28(); }

extern "C" void fn_027fea30();

extern "C" void fn_0280c424() { fn_027fea30(); }

extern "C" void fn_027fea34();

extern "C" void fn_0280c428() { fn_027fea34(); }

extern "C" void fn_027fea38();

extern "C" void fn_0280c42c() { fn_027fea38(); }

extern "C" unsigned data_104e7474;

extern "C" float data_104e7478;

extern "C" float data_104e747c;

extern "C" unsigned data_104e7480;

extern "C" const float data_1013b740;

extern "C" const float data_1013b744;

extern "C" void fn_0280c434() {
    data_104e7474 = 0;
    data_104e7478 = data_1013b740;
    data_104e747c = data_1013b744;
    data_104e7480 = 0x8004efu;
}

extern "C" bool fn_0280c474(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0280c480(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0280c48c(void* p) { return false; }

extern "C" bool fn_0280c494(void* p) { return false; }

extern "C" bool fn_0280c49c(void* p) { return true; }

extern "C" bool fn_0280c4a4(void* p) { return false; }

extern "C" bool fn_0280c4ac(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0280c4c4(const void* object) {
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

extern "C" void* fn_0280c4cc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0280c4ec(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0280c4f4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d0e0, data_1048d0e4, data_1013b730, Pointer,
                            data_1048d0d8, data_1048d0dc, data_1013b720, Pointer, data_10485ed8,
                            data_10486e88, data_1013b710, Pointer, data_10485ed0, data_10486d38,
                            data_1013b700);

extern "C" bool fn_0280c500(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
