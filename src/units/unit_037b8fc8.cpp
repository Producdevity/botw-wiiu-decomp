#include "botw/descriptor_predicate.h"
#include "botw/proc_accessor.h"
#include "botw/teardown.h"

namespace {
struct Selection {
    unsigned char unknown_0[16];
    unsigned short current;
    unsigned short previous;
    unsigned short pending;
};
} // namespace

extern "C" void fn_037b7cd4(void* receiver, unsigned short index) {
    Selection* fields = static_cast<Selection*>(receiver);
    const unsigned short previous = fields->current;
    fields->current = index;
    fields->previous = previous;
    fields->pending = 0xffff;
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030e9980(void* storage, const void* source);

extern "C" const unsigned char data_1031b5d0[];

namespace {
struct WordPair {
    unsigned first;
    unsigned second;
};

struct Object {
    unsigned char unknown_0[12];
    const unsigned char* vtable;
    unsigned short slots[4];
    WordPair pair;
};
typedef char ObjectSize[sizeof(Object) == 32 ? 1 : -1];

inline WordPair* construct_pair(WordPair* pair) {
    if (!pair)
        pair = static_cast<WordPair*>(fn_0308e578(sizeof(WordPair)));
    if (pair) {
        pair->first = 0;
        pair->second = 0;
    }
    return pair;
}
} // namespace

extern "C" void* fn_037b7cf0(void* storage, const void* source) {
    Object* object = static_cast<Object*>(storage);
    if (!object) {
        object = static_cast<Object*>(fn_0308e578(sizeof(Object)));
        if (!object)
            return object;
    }
    fn_030e9980(object, source);
    object->vtable = data_1031b5d0;
    object->slots[0] = 0xffff;
    object->slots[1] = 0xffff;
    object->slots[2] = 0xffff;
    object->slots[3] = 0xffff;
    construct_pair(&object->pair);
    return object;
}

extern "C" char data_10263910[];

extern "C" unsigned int fn_037b81a4(void* receiver,
                                    const descriptor_predicate::Descriptor* descriptor);

extern "C" void fn_037b7e9c(void* receiver, unsigned int index, void* value);

extern "C" void fn_037b8284(void* receiver, const void* key, void* value) {
    unsigned int result;
    unsigned int found;
    descriptor_predicate::Descriptor* query;
    descriptor_predicate::Descriptor descriptor;
    descriptor.payload = key;
    descriptor.dispatch = data_10263910;
    query = &descriptor;
    result = fn_037b81a4(receiver, query);
    unsigned int index = result;
    found = index;
    if (index != 0xffff) {
        fn_037b7e9c(receiver, found, value);
    }
}

extern "C" bool fn_037b9114(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_037b9120(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_037b912c(void* p) { return false; }

extern "C" bool fn_037b9134(void* p) { return false; }

extern "C" bool fn_037b913c(void* p) { return true; }

extern "C" bool fn_037b9144(void* p) { return true; }

extern "C" bool fn_037b9158(void* p) { return false; }

extern "C" bool fn_037b9160(void* p) { return false; }

extern "C" bool fn_037b9168(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_037b91fc(const void* object) {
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

extern "C" void* fn_037b9204(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_037b9224(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_037b922c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void fn_037b92e4(ProcAccessor* accessor);

extern "C" void fn_037b9460(ProcAccessor* accessor, unsigned flags) {
    if (accessor) {
        fn_037b92e4(accessor);
        if (flags & 1)
            fn_0308e6d0(accessor);
    }
}

extern "C" int fn_037b94b0(const unsigned* a, const unsigned* b) {
    if (*a < *b)
        return -1;
    return *a > *b;
}
