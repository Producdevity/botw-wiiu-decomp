#include "botw/ranged_handle.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_028fcae0_3c {
    RangedHandle handle_0;
    unsigned char unknown_1c[8];
    unsigned char handle_24[4];

    void release() {
        fn_0378da14(handle_24);
        handle_0.release();
    }
};

struct Opaque_028fcae0 {
    unsigned char unknown_0[48];
    unsigned char handle_30[4];
    unsigned char unknown_34[8];
    Opaque_028fcae0_3c member_3c;
    unsigned char unknown_64[28];
    unsigned char handle_80[4];
};

extern "C" void fn_028fcae0(Opaque_028fcae0* self, unsigned flags) {
    if (self) {
        fn_0378da14(self->handle_80);
        if (&self->member_3c) {
            self->member_3c.release();
        }
        fn_0378da14(self->handle_30);
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_028fcb88(void* p) { return true; }

struct Opaque_028fcfc0 {
    void* owner;
    unsigned char unknown_04[44];
    unsigned char handle[8];
};

extern "C" void fn_02b74ac8(void* owner);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_037b8284(void* receiver, const void* key, void* value);

extern "C" int data_1015ec88;

extern "C" void fn_028fcfc0(Opaque_028fcfc0* self) {
    fn_02b74ac8(self->owner);
    fn_0378da14(self->handle);
    fn_037b8284(self, &data_1015ec88, 0);
}

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" int data_1015ec90;

extern "C" void fn_028fd00c(void* object, void* unused) {
    fn_0378da14((char*)object + 0x30);
    fn_037b8284(object, &data_1015ec90, 0);
}

extern "C" void fn_02b74ac8(void* owner);

extern "C" void fn_0348e0e0(void* manager, void* value);

extern "C" void fn_028fd050(void* object, void* value);

namespace {
struct Owner {
    char unknown_0[0xF4];
    void* manager;
};

struct Object {
    Owner* owner;
    char unknown_4[0x98];
    unsigned char flag;
};
} // namespace

extern "C" void fn_028fe258(void* object) {
    fn_02b74ac8(((Object*)object)->owner);
    void* manager = ((Object*)object)->owner->manager;
    if (manager != 0) {
        fn_0348e0e0(manager, (void*)((Object*)object)->flag);
    }
    fn_028fd050(object, (void*)1);
}

extern "C" unsigned char data_1015ed70[];

extern "C" unsigned char data_1015ed80[];

extern "C" unsigned char data_1015ed8c[];

extern "C" unsigned char data_1015ed98[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030e9c7c(void*, void*, void*);

struct StalPartNormal {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_028fe2ac(StalPartNormal* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_1015ed70;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1015ed80;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1015ed8c;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1015ed98;
    }
    fn_030e9c7c(self, &self->params[3], &key);
}

extern "C" bool fn_028fe698(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_028fe80c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028fe818(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028fe824(void* p) { return false; }

extern "C" bool fn_028fe82c(void* p) { return false; }

extern "C" bool fn_028fe834(void* p) { return true; }

extern "C" bool fn_028fe83c(void* p) { return false; }

extern "C" bool fn_028fe844(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028fe9a8(const void* object) {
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
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_028fe9b0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028fe9d0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028fe9d8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_028fe9e8(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dc84, data_1048dc88, data_1015ebcc, Token,
                            data_10485ed8, data_10486e88, data_1015ebbc, Token, data_10485ed0,
                            data_10486d38, data_1015ebac);

extern "C" bool fn_028fe9f0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
