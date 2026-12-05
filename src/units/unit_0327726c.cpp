#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_03276c9c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1029d844[];

extern "C" void* fn_03276cf0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1029d844;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" int fn_03276d5c() { return 1; }

extern "C" void fn_03277200() {}

extern "C" unsigned char data_1029d824[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_03277204(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1029d824;
    }
    fn_030e9b44(self, (char*)self + 32, &key);
}

extern "C" bool fn_032773b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032773c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032773d0(void* p) { return false; }

extern "C" bool fn_032773d8(void* p) { return false; }

extern "C" bool fn_032773e0(void* p) { return true; }

extern "C" bool fn_032773e8(void* p) { return false; }

extern "C" bool fn_032773f0(void* p) { return false; }

extern "C" bool fn_032773f8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_03277410(const void* object) {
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

extern "C" void* fn_03277418(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_03277438(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_03277440(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b304, data_1048b308, data_1029d7f8, Token,
                            data_10485ed8, data_10486e88, data_1029d7e8, Token, data_10485ed0,
                            data_10486d38, data_1029d7d8);

extern "C" bool fn_0327744c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
