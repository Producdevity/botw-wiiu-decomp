#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10123a58[];

extern "C" void* fn_0274d030(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10123a58;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    *(unsigned char*)((char*)storage + 40) = 0;
    *(unsigned*)((char*)storage + 44) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0274d0a8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0274d0fc(void*, void*) { return true; }

extern "C" void* fn_02c19904(void* context, int index);

extern "C" int fn_02c19940(void*);

namespace {
struct Entry {
    char unknown_0[24];
    unsigned int flags;
};
} // namespace

extern "C" int fn_0274d12c(int* object) {
    unsigned int flags;
    void* entry;

    if (fn_02c19940((void*)(*object)) != 0) {
        entry = fn_02c19904((void*)(*object), 0);
        if (entry != 0) {
            flags = ((Entry*)entry)->flags;
            if (!(flags & 1) && !((flags >> 1U) & 1)) {
                return 1;
            }
        }
    }
    return 0;
}

extern "C" void fn_0274d300(void*) {}

extern "C" unsigned char data_10123a2c[];

extern "C" unsigned char data_10123a38[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_0274d304(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10123a2c;
        fn_030e9b44(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10123a38;
    }
    fn_030e9b44(self, (char*)self + 36, &key);
}

extern "C" bool fn_0274d45c(void*) { return false; }

extern "C" bool fn_0274d464(void*) { return false; }

extern "C" bool fn_0274d46c(void* p) { return true; }

extern "C" bool fn_0274d474(void* p) { return false; }

extern "C" bool fn_0274d47c(void* p) { return false; }

extern "C" bool fn_0274d484(void*) { return true; }

extern "C" void fn_0274d48c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0274d49c(const void* object) {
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

extern "C" void* fn_0274d4a4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0274d4c4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0274d4cc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cb3c, data_1048cb40, data_10123a00, Token,
                            data_10485ed8, data_10486e88, data_101239f0, Token, data_10485ed0,
                            data_10486d38, data_101239e0);

extern "C" bool fn_0274d4d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
