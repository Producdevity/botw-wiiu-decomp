#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_028a4abc(void*, const void*);

extern "C" unsigned char data_100d30b0[];

extern "C" void* fn_0250c1f0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(136);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_028a4abc(storage, a);
    *(const void**)((char*)storage + 12) = data_100d30b0;
    *(unsigned*)((char*)storage + 128) = 0;
    *(unsigned char*)((char*)storage + 132) = 0;
    return storage;
}

extern "C" bool fn_0250c260(void*, void*) { return true; }

struct Opaque_0250c2d0_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};

struct Opaque_0250c2d0 {
    void* context;
    unsigned char unknown_04[28];
    unsigned char handle_20[28];
    unsigned char flag_3c;
    unsigned char unknown_3d[3];
    Opaque_0250c2d0_vtable* vtable_40;
};

extern "C" void fn_0339bd70(void*);

extern "C" void fn_037b8284(void* receiver, const void* key, void* value);

extern "C" void fn_0378da14(void* handle);

extern "C" int data_100d3088;

extern "C" void fn_0250c2d0(Opaque_0250c2d0* self) {
    unsigned char cleared = 0;
    self->flag_3c = cleared;
    fn_0378da14(self->handle_20);
    self->vtable_40->release(self->handle_20);
    fn_0339bd70(self->context);
    fn_037b8284(self, &data_100d3088, 0);
}

extern "C" void fn_0250c43c(void*) {}

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" unsigned char data_100d3098[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0250c440(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d3098;
    }
    fn_030ea0cc(self, (char*)self + 128, &key);
}

extern "C" unsigned data_104ce334;

extern "C" float data_104ce338;

extern "C" float data_104ce33c;

extern "C" unsigned data_104ce340;

extern "C" const float data_100d30a8;

extern "C" const float data_100d30ac;

extern "C" void fn_0250c480() {
    data_104ce334 = 0;
    data_104ce338 = data_100d30a8;
    data_104ce33c = data_100d30ac;
    data_104ce340 = 0x8004efu;
}

extern "C" bool fn_0250c4c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0250c4cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0250c4d8(void*) { return false; }

extern "C" bool fn_0250c4e0(void*) { return false; }

extern "C" bool fn_0250c4e8(void* p) { return true; }

extern "C" bool fn_0250c4f0(void* p) { return false; }

extern "C" bool fn_0250c4f8(void*) { return true; }

extern "C" void fn_0250c500(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0250c510(const void* object) {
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

extern "C" void* fn_0250c518(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0250c538(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0250c540(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b588, data_1048b58c, data_100d3078, Pointer,
                            data_1048b260, data_1048b25c, data_100d3068, Pointer, data_10485ed8,
                            data_10486e88, data_100d3058, Pointer, data_10485ed0, data_10486d38,
                            data_100d3048);

extern "C" bool fn_0250c550(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
