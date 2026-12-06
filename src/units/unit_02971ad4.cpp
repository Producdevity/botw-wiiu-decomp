#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02971948(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1017139c[];

extern "C" void* fn_02971950(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1017139c;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_029719bc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02971a10(void*, void*) { return true; }

extern "C" int fn_0294d674(int, int);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" int data_10171378;

extern "C" int data_10171380;

namespace {
struct Owner {
    int id;
    unsigned char unknown_4[0x1C];
    int* otherId;
};
inline int matchesId(int a, int b) { return fn_0294d674(a, b); }
} // namespace

extern "C" void fn_02971a18(void* object, void* output) {
    int* table = &data_10171380;
    if (matchesId(((Owner*)object)->id, *((Owner*)object)->otherId) != 0) {
        table = &data_10171378;
    }
    fn_037b8284(object, table, output);
}

extern "C" void fn_02971a90(void*) {}

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" unsigned char data_10171388[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02971a94(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10171388;
    }
    fn_030e9b44(self, (char*)self + 32, &key);
}

extern "C" bool fn_02971b28(void*) { return false; }

extern "C" bool fn_02971b30(void*) { return false; }

extern "C" bool fn_02971b38(void* p) { return true; }

extern "C" bool fn_02971b40(void* p) { return false; }

extern "C" bool fn_02971b48(void* p) { return false; }

extern "C" bool fn_02971b50(void*) { return true; }

extern "C" void fn_02971b58(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02971b68(const void* object) {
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

extern "C" void* fn_02971b70(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02971b90(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02971b98(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e254, data_1048e258, data_10171368, Token,
                            data_10485ed8, data_10486e88, data_10171358, Token, data_10485ed0,
                            data_10486d38, data_10171348);

extern "C" bool fn_02971ba4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
