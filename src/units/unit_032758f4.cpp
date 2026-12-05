#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_03274158(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_032741b0(void* storage) {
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

extern "C" void fn_03274cc4(int value, void* object) {
    *(int*)((char*)object + 32) = 0;
    *(unsigned char*)((char*)object + 40) = 1;
}

extern "C" void fn_032756dc(void* object) {
    *(unsigned char*)((char*)object + 496) = 0;
    *(unsigned char*)((char*)object + 497) = 0;
    *(int*)((char*)object + 500) = 0;
}

extern "C" unsigned char data_1029d4f4[];

extern "C" unsigned char data_1029d504[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9fac(void*, void*, void*);

extern "C" void fn_03275880(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1029d4f4;
        fn_030e9fac(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1029d504;
    }
    fn_030e9fac(self, (char*)self + 40, &key);
}

extern "C" bool fn_03276344(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03276350(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0327635c(void* p) { return false; }

extern "C" bool fn_03276364(void* p) { return false; }

extern "C" bool fn_0327636c(void* p) { return true; }

extern "C" bool fn_03276374(void* p) { return false; }

extern "C" bool fn_0327637c(void* p) { return false; }

extern "C" bool fn_03276384(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0327639c(const void* object) {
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

extern "C" void* fn_032763a4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_032763c4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_032763cc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490244, data_1049295c, data_1029d14c, Token,
                            data_10485ed8, data_10486e88, data_1029d13c, Token, data_10485ed0,
                            data_10486d38, data_1029d12c);

extern "C" bool fn_032763d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
