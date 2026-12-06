#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100cca1c[];

extern "C" void* fn_024e5724(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100cca1c;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024e5788(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_024e57dc(void*, void*) { return true; }

extern "C" void fn_024e57e4(void** object);

namespace {
struct VTable {
    char unknown_0[0x30C];
    void (*method_30c)(void*);
};

struct Owner {
    char unknown_0[0xE8];
    VTable* vtable;
};
} // namespace

extern "C" void fn_024e57f4(void** object) {
    Owner* owner = (Owner*)*object;
    owner->vtable->method_30c(owner);
    fn_024e57e4(object);
}

extern "C" void fn_024e58f4(void*) {}

extern "C" unsigned data_104cc714;

extern "C" float data_104cc718;

extern "C" float data_104cc71c;

extern "C" unsigned data_104cc720;

extern "C" const float data_100cca14;

extern "C" const float data_100cca18;

extern "C" void fn_024e58fc() {
    data_104cc714 = 0;
    data_104cc718 = data_100cca14;
    data_104cc71c = data_100cca18;
    data_104cc720 = 0x8004efu;
}

extern "C" bool fn_024e593c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024e5948(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024e5954(void*) { return false; }

extern "C" bool fn_024e595c(void*) { return false; }

extern "C" bool fn_024e5964(void* p) { return true; }

extern "C" bool fn_024e596c(void* p) { return false; }

extern "C" bool fn_024e5974(void* p) { return false; }

extern "C" bool fn_024e597c(void*) { return true; }

extern "C" void fn_024e5984(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_024e5994(const void* object) {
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

extern "C" void* fn_024e599c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024e59bc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024e59c4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b3b0, data_1048b3b4, data_100cc9e8, Token,
                            data_10485ed8, data_10486e88, data_100cc9d8, Token, data_10485ed0,
                            data_10486d38, data_100cc9c8);

extern "C" bool fn_024e59d0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
