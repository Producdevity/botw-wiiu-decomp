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

extern "C" void* fn_0255777c(void* storage) {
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

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100ddf08[];

extern "C" void* fn_025577bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100ddf08;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0255782c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" int fn_02557880(void* object) {
    *(int*)((char*)object + 36) = 0;
    return 1;
}

extern "C" void fn_025578c8(void*) {}

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" unsigned char data_100ddef8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_025578cc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ddef8;
    }
    fn_030e9b44(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104d0890;

extern "C" float data_104d0894;

extern "C" float data_104d0898;

extern "C" unsigned data_104d089c;

extern "C" const float data_100ddf00;

extern "C" const float data_100ddf04;

extern "C" void fn_0255790c() {
    data_104d0890 = 0;
    data_104d0894 = data_100ddf00;
    data_104d0898 = data_100ddf04;
    data_104d089c = 0x8004efu;
}

extern "C" bool fn_0255794c(void*) { return false; }

extern "C" bool fn_02557954(void*) { return false; }

extern "C" bool fn_0255795c(void* p) { return true; }

extern "C" bool fn_02557964(void* p) { return false; }

extern "C" bool fn_0255796c(void* p) { return false; }

extern "C" bool fn_02557974(void*) { return true; }

extern "C" void fn_0255797c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0255798c(const void* object) {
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

extern "C" void* fn_02557994(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025579b4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025579bc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b8e8, data_1048b8ec, data_100dded8, Token,
                            data_10485ed8, data_10486e88, data_100ddec8, Token, data_10485ed0,
                            data_10486d38, data_100ddeb8);

extern "C" bool fn_025579c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
