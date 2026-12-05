#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100f4ec4[];

extern "C" void* fn_026049a4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100f4ec4;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02604a14(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02604a68(void*, void*) { return true; }

extern "C" void fn_02604cbc(void*) {}

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" unsigned char data_100f4eb0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02604cc0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f4eb0;
    }
    fn_030e9b44(self, (char*)self + 32, &key);
}

extern "C" bool fn_02604d8c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02604d98(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02604da4(void*) { return false; }

extern "C" bool fn_02604dac(void*) { return false; }

extern "C" bool fn_02604db4(void* p) { return true; }

extern "C" bool fn_02604dbc(void* p) { return false; }

extern "C" bool fn_02604dc4(void* p) { return false; }

extern "C" bool fn_02604dcc(void*) { return true; }

extern "C" void fn_02604dd4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02604de4(const void* object) {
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

extern "C" void* fn_02604dec(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02604e0c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02604e14(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bef4, data_1048bef8, data_100f4e78, Token,
                            data_10485ed8, data_10486e88, data_100f4e68, Token, data_10485ed0,
                            data_10486d38, data_100f4e58);

extern "C" bool fn_02604e20(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
