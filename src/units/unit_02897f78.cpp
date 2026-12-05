#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" bool fn_02897504(void* p) { return true; }

extern "C" unsigned char data_10151134[];

extern "C" unsigned char data_10151154[];

extern "C" unsigned char data_10151144[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" void fn_0289783c(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10151154;
            key.string = (const char*)data_10151134;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9b44(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10151144;
    }
    last_ref = key_ref;
    fn_030e9b44(self, (char*)self + 40, last_ref);
}

extern "C" bool fn_028978d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028978dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028978e8(void* p) { return false; }

extern "C" bool fn_028978f0(void* p) { return false; }

extern "C" bool fn_028978f8(void* p) { return true; }

extern "C" bool fn_02897900(void* p) { return false; }

extern "C" bool fn_02897908(void* p) { return false; }

extern "C" bool fn_02897910(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02897928(const void* object) {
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

extern "C" void* fn_02897930(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02897950(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02897958(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d918, data_1048d91c, data_101510e8, Token,
                            data_10485ed8, data_10486e88, data_101510d8, Token, data_10485ed0,
                            data_10486d38, data_101510c8);

extern "C" bool fn_02897964(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned fn_02897a20(void* p) { return *(unsigned*)(*(char**)((char*)p + 32) + 0); }

extern "C" unsigned fn_02897a2c(void* p) { return *(unsigned*)(*(char**)((char*)p + 36) + 0); }

extern "C" unsigned fn_02897a38(void* p) { return *(unsigned*)(*(char**)((char*)p + 40) + 0); }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02897a44(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" int data_10151364;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02898410(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02897a98(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(56);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02898410(storage, a);
    *(const void**)((char*)storage + 12) = &data_10151364;
    *(int*)((char*)storage + 44) = 0;
    void* field = (char*)storage + 44;
    void* member = (char*)field + 4;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_02897b38(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_02897b8c(void* p) { return true; }

extern "C" unsigned char data_10151344[];

extern "C" unsigned char data_10151328[];

extern "C" void fn_028986c0(void*);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_02897efc(void* self) {
    SafeString key;
    if (true) {
        fn_028986c0(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10151344;
        fn_030e9aa8(self, (char*)self + 48, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10151328;
    }
    fn_030e9d18(self, (char*)self + 44, &key);
}

extern "C" bool fn_028981a0(void* p) { return false; }

extern "C" bool fn_028981a8(void* p) { return false; }

extern "C" bool fn_028981b0(void* p) { return true; }

extern "C" bool fn_028981b8(void* p) { return false; }

extern "C" bool fn_028981c0(void* p) { return false; }

extern "C" bool fn_028981c8(void* p) { return true; }

extern "C" int fn_028981d4(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_028981dc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028981fc(void*, const void*) { return false; }

extern "C" void fn_02898204(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_028982fc(void* p) { return false; }

extern "C" bool fn_02898304(void* p) { return false; }

extern "C" bool fn_0289830c(void* p) { return false; }
