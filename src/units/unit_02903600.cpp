#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1015ff18;

extern "C" void* fn_037b7cf0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_029028a4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(68);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = &data_1015ff18;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned char*)((char*)storage + 36) = 0;
    *(unsigned*)((char*)storage + 40) = 0;
    *(unsigned*)((char*)storage + 44) = 0;
    *(unsigned*)((char*)storage + 48) = 0;
    *(unsigned*)((char*)storage + 52) = 0;
    *(unsigned*)((char*)storage + 56) = 0;
    *(unsigned*)((char*)storage + 60) = 0;
    *(unsigned*)((char*)storage + 64) = 0;
    return storage;
}

typedef int s32;

extern "C" void fn_034c44a4(void*, int);

extern "C" void* data_10463748;

namespace {
struct Inner {
    unsigned char padding_0[0x3A0];
    void* target;
};

struct Object {
    Inner* inner;
    unsigned char padding_4[0x28 - 4];
    s32 state;
};
} // namespace

extern "C" void fn_0290315c(void* object) {
    Inner* inner;
    void* target;

    if ((void*)data_10463748 != 0) {
        inner = ((Object*)object)->inner;
        if (inner != 0) {
            target = inner->target;
            if (target != 0) {
                fn_034c44a4(target, 0);
            }
        }
        ((Object*)object)->state = 0;
    }
}

extern "C" void fn_0290315c(void*);

extern "C" void fn_03458474(void*);

extern "C" void fn_03485f68(void*);

namespace {
struct Owner {
    char padding_0[0x30];
    void* first;
    void* second;
    void* third;
};
} // namespace

extern "C" void fn_02903444(void* object) {
    void* first = ((Owner*)object)->first;
    if (first != 0) {
        fn_03458474(first);
    }
    void* second = ((Owner*)object)->second;
    if (second != 0) {
        fn_03485f68(second);
    }
    void* third = ((Owner*)object)->third;
    if (third != 0) {
        fn_03485f68(third);
    }
    fn_0290315c(object);
}

extern "C" unsigned char data_1015ff04[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" void fn_029034a4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1015ff04;
    }
    fn_030e9c7c(self, (char*)self + 32, &key);
}

extern "C" bool fn_02903660(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0290366c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02903678(void*) { return false; }

extern "C" bool fn_02903680(void* p) { return true; }

extern "C" bool fn_02903688(void* p) { return false; }

extern "C" void fn_02903690(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_029036a0(const void* object) {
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

extern "C" void* fn_029036a8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029036c8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029036d0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dccc, data_1048dcd0, data_1015fe78, Token,
                            data_10485ed8, data_10486e88, data_1015fe68, Token, data_10485ed0,
                            data_10486d38, data_1015fe58);

extern "C" bool fn_029036dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
