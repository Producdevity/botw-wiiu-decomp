#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

typedef unsigned char u8;

namespace {
struct Node {
    unsigned char padding_0[0x30];
    u8* active;
};
} // namespace

extern "C" int fn_037b7e30(void*);

extern "C" u8 fn_02974b30(void* object) {
    Node* node = (Node*)object;
    s32 result = 1;
    if (*node->active == 0 && fn_037b7e30(object) == 0) {
        result = 0;
    }
    return result;
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1017210c[];

extern "C" void* fn_02974b7c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1017210c;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02974be8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02974c3c(void*, void*) { return true; }

extern "C" void fn_02974cf4(void*) {}

extern "C" unsigned char data_101720f0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02974cf8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101720f0;
    }
    fn_030e9be0(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104f4268;

extern "C" float data_104f426c;

extern "C" float data_104f4270;

extern "C" unsigned data_104f4274;

extern "C" const float data_10172104;

extern "C" const float data_10172108;

extern "C" void fn_02974d38() {
    data_104f4268 = 0;
    data_104f426c = data_10172104;
    data_104f4270 = data_10172108;
    data_104f4274 = 0x8004efu;
}

extern "C" bool fn_02974d78(void*) { return false; }

extern "C" bool fn_02974d80(void*) { return false; }

extern "C" bool fn_02974d88(void* p) { return true; }

extern "C" bool fn_02974d90(void* p) { return false; }

extern "C" bool fn_02974d98(void* p) { return false; }

extern "C" bool fn_02974da0(void*) { return true; }

extern "C" void fn_02974da8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02974db8(const void* object) {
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

extern "C" void* fn_02974dc0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02974de0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02974de8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e294, data_1048e298, data_101720cc, Token,
                            data_10485ed8, data_10486e88, data_101720bc, Token, data_10485ed0,
                            data_10486d38, data_101720ac);

extern "C" bool fn_02974df4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
