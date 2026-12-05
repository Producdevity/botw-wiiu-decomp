#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_100c8fa4;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02851ab8(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_024cbfb8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(72);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02851ab8(storage, a);
    *(const void**)((char*)storage + 12) = &data_100c8fa4;
    *(int*)((char*)storage + 60) = 0;
    void* field = (char*)storage + 60;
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

extern "C" void fn_02851b44(void* object, unsigned flags);

extern "C" void fn_024cc058(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02851b44, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_100c8f78[];

extern "C" unsigned char data_100c8f80[];

extern "C" void fn_02851b98(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_024cc0bc(void* self) {
    SafeString key;
    if (true) {
        fn_02851b98(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100c8f78;
        fn_030e9be0(self, (char*)self + 60, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100c8f80;
    }
    fn_030e9aa8(self, (char*)self + 64, &key);
}

extern "C" unsigned data_104cba68;

extern "C" float data_104cba6c;

extern "C" float data_104cba70;

extern "C" unsigned data_104cba74;

extern "C" const float data_100c8f9c;

extern "C" const float data_100c8fa0;

extern "C" void fn_024cc254() {
    data_104cba68 = 0;
    data_104cba6c = data_100c8f9c;
    data_104cba70 = data_100c8fa0;
    data_104cba74 = 0x8004efu;
}

extern "C" bool fn_024cc294(void* p) { return false; }

extern "C" bool fn_024cc29c(void* p) { return false; }

extern "C" bool fn_024cc2a4(void* p) { return true; }

extern "C" bool fn_024cc2ac(void* p) { return false; }

extern "C" bool fn_024cc2b4(void* p) { return false; }

extern "C" bool fn_024cc2bc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_024cc2d4(const void* object) {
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

extern "C" void* fn_024cc2dc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024cc2fc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024cc304(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048b258, data_1048b254, data_100c8f68, Pointer,
                            data_1048b250, data_1048b24c, data_100c8f58, Pointer, data_1048b248,
                            data_1048b244, data_100c8f48, Token, data_10485ed8, data_10486e88,
                            data_100c8f38, Token, data_10485ed0, data_10486d38, data_100c8f28);

extern "C" bool fn_024cc3d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
