#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_026ed148(void* storage) {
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

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026ed210(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_026ed264(void* p) { return true; }

extern "C" unsigned char data_101186f4[];

extern "C" unsigned char data_101186fc[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_026ed484(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101186f4;
        fn_030e9be0(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101186fc;
    }
    fn_030e9be0(self, (char*)self + 36, &key);
}

extern "C" bool fn_026ed54c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026ed558(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026ed564(void* p) { return false; }

extern "C" bool fn_026ed56c(void* p) { return false; }

extern "C" bool fn_026ed574(void* p) { return true; }

extern "C" bool fn_026ed57c(void* p) { return false; }

extern "C" bool fn_026ed584(void* p) { return false; }

extern "C" bool fn_026ed58c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026ed5a4(const void* object) {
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

extern "C" void* fn_026ed5ac(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026ed5cc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026ed5d4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c800, data_1048c7fc, data_101186cc, Token,
                            data_10485ed8, data_10486e88, data_101186bc, Token, data_10485ed0,
                            data_10486d38, data_101186ac);

extern "C" bool fn_026ed5e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
