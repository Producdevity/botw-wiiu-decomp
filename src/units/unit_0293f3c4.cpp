#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_1016bcc4[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02550308(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0293f038(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(148);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02550308(storage, a);
    *(const void**)((char*)storage + 12) = data_1016bcc4;
    void* member = (char*)storage + 136;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        int offset = 0;
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + offset) = data_10263a00;
    }
    *(unsigned*)((char*)storage + 144) = 0;
    return storage;
}

extern "C" void fn_02550514(void* object, unsigned flags);

extern "C" void fn_0293f0d4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02550514, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_1016bc8c[];

extern "C" unsigned char data_1016bc78[];

extern "C" void fn_0255124c(void*);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_0293f220(void* self) {
    SafeString key;
    if (true) {
        fn_0255124c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016bc8c;
        fn_030e9aa8(self, (char*)self + 136, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016bc78;
    }
    fn_030e9ff4(self, (char*)self + 144, &key);
}

extern "C" void fn_02551418(void*);

extern "C" void fn_0339bd38(void*, void*);

extern "C" void fn_0293f29c(void** object) {
    void* owner;

    owner = *object;
    fn_0339bd38(owner, (char*)object + 0x28);
    fn_0339bd38(owner, (char*)object + 0x88);
    fn_02551418(object);
}

extern "C" bool fn_0293f420(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0293f42c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0293f438(void* p) { return false; }

extern "C" bool fn_0293f440(void* p) { return false; }

extern "C" bool fn_0293f448(void* p) { return true; }

extern "C" bool fn_0293f450(void* p) { return false; }

extern "C" bool fn_0293f458(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0293f470(const void* object) {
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

extern "C" void* fn_0293f478(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0293f498(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0293f4a0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048e0c0, data_1048e0c4, data_1016bc68, Pointer,
                            data_1048b3b8, data_1048b3bc, data_1016bc58, Pointer, data_10485ed8,
                            data_10486e88, data_1016bc48, Pointer, data_10485ed0, data_10486d38,
                            data_1016bc38);

extern "C" bool fn_0293f4ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
