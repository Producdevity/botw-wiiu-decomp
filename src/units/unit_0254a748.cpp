#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"
#include "botw/safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02545fec(void*, const void*);

extern "C" unsigned char data_100dbdac[];

extern "C" void* fn_02549678(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02545fec(storage, a);
    *(const void**)((char*)storage + 12) = data_100dbdac;
    *(unsigned*)((char*)storage + 56) = 0;
    return storage;
}

extern "C" void fn_02546094(void* object, unsigned flags);

extern "C" void fn_025496e4(void* object, unsigned flags) {
    teardown::destroy<fn_02546094, 0, 0>(object, flags);
}

extern "C" void fn_025498b4(void* p, unsigned* q) {
    if (q) {
        const unsigned* s = *(const unsigned**)((char*)p + 56);
        q[0] = s[0];
        q[1] = s[1];
        q[2] = s[2];
    }
}

extern "C" bool fn_025498dc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02549920(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0254992c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02549938(void*) { return false; }

extern "C" bool fn_02549940(void*) { return false; }

extern "C" bool fn_02549948(void* p) { return true; }

extern "C" bool fn_02549950(void* p) { return false; }

extern "C" bool fn_02549958(void* p) { return false; }

extern "C" bool fn_02549960(void*) { return true; }

extern "C" void fn_02549968(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02549b08(const void* object) {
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

extern "C" void* fn_02549b10(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02549b30(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02549b38(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" float fn_02549b44(void* p) { return *(float*)(*(char**)((char*)p + 36) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b870, data_1048b874, data_100dbd90, Pointer,
                            data_1048b854, data_1048b850, data_100dbd80, Pointer, data_10485ed8,
                            data_10486e88, data_100dbd70, Pointer, data_10485ed0, data_10486d38,
                            data_100dbd60);

extern "C" bool fn_02549b50(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" unsigned char data_100dbf30[];

extern "C" void* fn_02549c4c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02545fec(storage, a);
    *(const void**)((char*)storage + 12) = data_100dbf30;
    *(unsigned*)((char*)storage + 56) = 0;
    return storage;
}

extern "C" void fn_02549cb8(void* object, unsigned flags) {
    teardown::destroy<fn_02546094, 0, 0>(object, flags);
}

extern "C" void fn_02549e88(void* p, unsigned* q) {
    if (q) {
        const unsigned* s = *(const unsigned**)((char*)p + 56);
        q[0] = s[0];
        q[1] = s[1];
        q[2] = s[2];
    }
}

extern "C" bool fn_02549eb0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02549ef4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02549f00(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02549f0c(void*) { return false; }

extern "C" bool fn_02549f14(void*) { return false; }

extern "C" bool fn_02549f1c(void* p) { return true; }

extern "C" bool fn_02549f24(void* p) { return false; }

extern "C" bool fn_02549f2c(void* p) { return false; }

extern "C" bool fn_02549f34(void*) { return true; }

extern "C" void fn_02549f3c(void*) {}

extern "C" int fn_0254a0dc(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_0254a0e4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0254a104(void*, const void*) { return false; }

extern "C" void fn_0254a10c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" float fn_0254a118(void* p) { return *(float*)(*(char**)((char*)p + 36) + 0); }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0254a2ac(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" unsigned char data_100dc0d8[];

extern "C" unsigned char data_100dc0f8[];

extern "C" unsigned char data_100dc0e4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_0254a670(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_100dc0f8;
            key.string = (const char*)data_100dc0d8;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100dc0e4;
    }
    last_ref = key_ref;
    fn_030e9d18(self, (char*)self + 40, last_ref);
}

extern "C" bool fn_0254a79c(void* p) { return false; }

extern "C" bool fn_0254a7a4(void* p) { return false; }

extern "C" bool fn_0254a7ac(void* p) { return true; }

extern "C" bool fn_0254a7b4(void* p) { return true; }

extern "C" bool fn_0254a7c0(void* p) { return false; }

extern "C" bool fn_0254a7c8(void* p) { return false; }

extern "C" bool fn_0254a7d0(void* p) { return true; }

extern "C" int fn_0254a7e8(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_0254a7f0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0254a810(void*, const void*) { return false; }

extern "C" void fn_0254a818(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
