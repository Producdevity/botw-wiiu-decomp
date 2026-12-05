#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0283651c(void* p) { return false; }

extern "C" int fn_02836524(void* p) { return 4; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02836530(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void fn_02834298(void* object, unsigned flags);

extern "C" void fn_02836618(void* object, unsigned flags) {
    teardown::destroy<fn_02834298, 0, 0>(object, flags);
}

struct Opaque_029505d0;

extern "C" void* fn_0351a68c(const Opaque_029505d0* object);

extern "C" void fn_03531d94();

extern "C" void fn_02836670(void* handle) {
    if (fn_0351a68c(static_cast<const Opaque_029505d0*>(handle)) != 0) {
        fn_03531d94();
    }
}

namespace {
struct Pair {
    unsigned char padding_0[0x50];
    const float* source;
    unsigned char padding_54[4];
    float first;
    float second;
};
} // namespace

extern "C" void fn_02834c48(void*);

extern "C" void fn_02836670(void*);

extern "C" void fn_0283669c(void* object) {
    Pair* pair = (Pair*)object;
    fn_02834c48(object);
    float value = *pair->source;
    pair->first = value;
    pair->second = value;
    fn_02836670(object);
}

extern "C" unsigned char data_10141d1c[];

extern "C" unsigned char data_10141d34[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_028354c8(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_02836a0c(void* self) {
    SafeString key;
    if (true) {
        fn_028354c8(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10141d1c;
        fn_030e9be0(self, (char*)self + 80, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10141d34;
    }
    fn_030e9ff4(self, (char*)self + 84, &key);
}

extern "C" bool fn_02837434(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02837440(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0283744c(void* p) { return false; }

extern "C" bool fn_02837454(void* p) { return false; }

extern "C" bool fn_0283745c(void* p) { return true; }

extern "C" bool fn_02837464(void* p) { return false; }

extern "C" bool fn_0283746c(void* p) { return false; }

extern "C" bool fn_02837474(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0283748c(const void* object) {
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

extern "C" void* fn_02837494(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028374b4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028374bc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_028374cc(void* p) { return false; }

extern "C" int fn_028374d4(void* p) { return 4; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048d4cc, data_1048d4d0, data_10141ad0, Pointer,
                            data_1048d4c4, data_1048d4c8, data_10141ac0, Pointer, data_10486fb0,
                            data_1048d4a0, data_10141ab0, Token, data_10485ed8, data_10486e88,
                            data_10141aa0, Token, data_10485ed0, data_10486d38, data_10141a90);

extern "C" bool fn_028374e0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
