#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0315942c(void*, const void*);

extern "C" unsigned char data_100c8478[];

extern "C" void* fn_024c5d68(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0315942c(storage, a);
    *(const void**)((char*)storage + 12) = data_100c8478;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void* fn_024c6198(void* object);

extern "C" void fn_024c46a0(void* entry, void* owner);

extern "C" void fn_0315a3b0(void* object, void* other);

extern "C" void fn_024c621c(void** object, void* other) {
    void* entry = fn_024c6198(object);
    if (entry != 0) {
        fn_024c46a0(entry, *object);
    }
    fn_0315a3b0(object, other);
}

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" unsigned char data_100c8460[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_024c6278(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100c8460;
    }
    fn_030ea284(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104cb86c;

extern "C" float data_104cb870;

extern "C" float data_104cb874;

extern "C" unsigned data_104cb878;

extern "C" const float data_100c8470;

extern "C" const float data_100c8474;

extern "C" void fn_024c6368() {
    data_104cb86c = 0;
    data_104cb870 = data_100c8470;
    data_104cb874 = data_100c8474;
    data_104cb878 = 0x8004efu;
}

extern "C" bool fn_024c63a8(void* p) { return false; }

extern "C" bool fn_024c63b0(void* p) { return false; }

extern "C" bool fn_024c63b8(void* p) { return true; }

extern "C" bool fn_024c63c0(void* p) { return true; }

extern "C" unsigned fn_024c63d8(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_024c63e0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024c6400(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048b1f4, data_1048b1f8, data_100c841c, Pointer,
                            data_1048b1ec, data_1048b1f0, data_100c840c, Pointer, data_1048b1e4,
                            data_1048b1e8, data_100c83fc, Token, data_10485ed8, data_10486e88,
                            data_100c83ec, Token, data_10485ed0, data_10486d38, data_100c83dc);

extern "C" bool fn_024c6414(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
