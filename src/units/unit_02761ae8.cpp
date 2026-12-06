#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"
#include "botw/ranged_handle.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101270d8[];

extern "C" void* fn_02760e7c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(160);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101270d8;
    {
        char* m1 = (char*)storage + 32;
        if (!m1)
            m1 = (char*)fn_0308e578(128);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
            *(unsigned*)(m1 + 12) = 0;
            *(unsigned*)(m1 + 16) = 0;
            *(unsigned*)(m1 + 20) = 0;
            *(unsigned*)(m1 + 24) = 0;
            *(unsigned*)(m1 + 28) = 0;
            *(unsigned*)(m1 + 32) = 0;
            *(unsigned*)(m1 + 36) = 0;
            *(unsigned*)(m1 + 40) = 0;
            *(unsigned*)(m1 + 44) = 0;
            *(unsigned*)(m1 + 48) = 0;
            *(unsigned*)(m1 + 52) = 0;
            *(unsigned*)(m1 + 56) = 0;
            *(unsigned*)(m1 + 60) = 0;
            *(unsigned*)(m1 + 64) = 0;
            *(unsigned*)(m1 + 68) = 0;
            *(unsigned*)(m1 + 72) = 0;
            *(unsigned*)(m1 + 76) = 0;
            *(unsigned*)(m1 + 80) = 0;
            *(unsigned*)(m1 + 84) = 0;
            *(unsigned*)(m1 + 88) = 0;
            *(unsigned*)(m1 + 92) = 0;
            *(unsigned*)(m1 + 96) = 0;
            *(unsigned*)(m1 + 100) = 0;
            *(unsigned*)(m1 + 104) = 0;
            *(unsigned*)(m1 + 108) = 0;
            *(unsigned*)(m1 + 112) = 0;
            *(unsigned*)(m1 + 116) = 0;
            *(unsigned*)(m1 + 120) = 0;
            *(unsigned*)(m1 + 124) = 0;
        }
    }
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02760f7c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02760fd0(void* p) { return true; }

extern "C" unsigned char data_10126dd8[];

extern "C" unsigned char data_10126f58[];

extern "C" unsigned char data_10126df0[];

extern "C" unsigned char data_10126f70[];

extern "C" unsigned char data_10126e08[];

extern "C" unsigned char data_10126f88[];

extern "C" unsigned char data_10126e20[];

extern "C" unsigned char data_10126fa0[];

extern "C" unsigned char data_10126e38[];

extern "C" unsigned char data_10126fb8[];

extern "C" unsigned char data_10126e50[];

extern "C" unsigned char data_10126fd0[];

extern "C" unsigned char data_10126e68[];

extern "C" unsigned char data_10126fe8[];

extern "C" unsigned char data_10126e80[];

extern "C" unsigned char data_10127000[];

extern "C" unsigned char data_10126e98[];

extern "C" unsigned char data_10127018[];

extern "C" unsigned char data_10126eb0[];

extern "C" unsigned char data_10127030[];

extern "C" unsigned char data_10126ec8[];

extern "C" unsigned char data_10127048[];

extern "C" unsigned char data_10126ee0[];

extern "C" unsigned char data_10127060[];

extern "C" unsigned char data_10126ef8[];

extern "C" unsigned char data_10127078[];

extern "C" unsigned char data_10126f10[];

extern "C" unsigned char data_10127090[];

extern "C" unsigned char data_10126f28[];

extern "C" unsigned char data_101270a8[];

extern "C" unsigned char data_10126f40[];

extern "C" unsigned char data_101270c0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ea084(void*, void*, void*);

struct MergedDungeonPartsRoot {
    unsigned char unknown_0[32];
    void* params[32];
};

extern "C" void fn_02760ff0(MergedDungeonPartsRoot* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10126dd8;
    if (true) {
        fn_030ea084(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10126f58;
    }
    if (true) {
        fn_030ea084(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10126df0;
    }
    if (true) {
        fn_030ea084(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10126f70;
    }
    if (true) {
        fn_030ea084(self, &self->params[3], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10126e08;
    }
    if (true) {
        fn_030ea084(self, &self->params[4], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10126f88;
    }
    if (true) {
        fn_030ea084(self, &self->params[5], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10126e20;
    }
    if (true) {
        fn_030ea084(self, &self->params[6], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10126fa0;
    }
    if (true) {
        fn_030ea084(self, &self->params[7], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10126e38;
    }
    if (true) {
        fn_030ea084(self, &self->params[8], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10126fb8;
    }
    if (true) {
        fn_030ea084(self, &self->params[9], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10126e50;
    }
    if (true) {
        fn_030ea084(self, &self->params[10], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10126fd0;
    }
    if (true) {
        fn_030ea084(self, &self->params[11], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10126e68;
    }
    if (true) {
        fn_030ea084(self, &self->params[12], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10126fe8;
    }
    if (true) {
        fn_030ea084(self, &self->params[13], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10126e80;
    }
    if (true) {
        fn_030ea084(self, &self->params[14], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10127000;
    }
    if (true) {
        fn_030ea084(self, &self->params[15], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10126e98;
    }
    if (true) {
        fn_030ea084(self, &self->params[16], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10127018;
    }
    if (true) {
        fn_030ea084(self, &self->params[17], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10126eb0;
    }
    if (true) {
        fn_030ea084(self, &self->params[18], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10127030;
    }
    if (true) {
        fn_030ea084(self, &self->params[19], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10126ec8;
    }
    if (true) {
        fn_030ea084(self, &self->params[20], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10127048;
    }
    if (true) {
        fn_030ea084(self, &self->params[21], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10126ee0;
    }
    if (true) {
        fn_030ea084(self, &self->params[22], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10127060;
    }
    if (true) {
        fn_030ea084(self, &self->params[23], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10126ef8;
    }
    if (true) {
        fn_030ea084(self, &self->params[24], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10127078;
    }
    if (true) {
        fn_030ea084(self, &self->params[25], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10126f10;
    }
    if (true) {
        fn_030ea084(self, &self->params[26], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10127090;
    }
    if (true) {
        fn_030ea084(self, &self->params[27], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10126f28;
    }
    if (true) {
        fn_030ea084(self, &self->params[28], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101270a8;
    }
    if (true) {
        fn_030ea084(self, &self->params[29], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10126f40;
    }
    if (true) {
        fn_030ea084(self, &self->params[30], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101270c0;
    }
    fn_030ea084(self, &self->params[31], &key);
}

extern "C" bool fn_02761424(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02761430(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0276143c(void* p) { return false; }

extern "C" bool fn_02761444(void* p) { return false; }

extern "C" bool fn_0276144c(void* p) { return true; }

extern "C" bool fn_02761454(void* p) { return false; }

extern "C" bool fn_0276145c(void* p) { return false; }

extern "C" bool fn_02761464(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0276147c(const void* object) {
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

extern "C" void* fn_02761484(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027614a4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027614ac(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cc28, data_1048cc2c, data_10126dc0, Token,
                            data_10485ed8, data_10486e88, data_10126db0, Token, data_10485ed0,
                            data_10486d38, data_10126da0);

extern "C" bool fn_027614b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_02761d84(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

struct Opaque_0276173c_28 {
    RangedHandle handle_0;

    void release() { handle_0.release(); }
};

struct Opaque_0276173c {
    unsigned char unknown_0[40];
    Opaque_0276173c_28 member_28;
    unsigned char unknown_44[24];
    unsigned char handle_5c[4];
};

extern "C" void fn_0276173c(Opaque_0276173c* self, unsigned flags) {
    if (self) {
        fn_0378da14(self->handle_5c);
        if (&self->member_28) {
            self->member_28.release();
        }
        fn_02761d84(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

typedef unsigned char u8;

extern "C" void fn_027617d0(void*);

extern "C" void fn_02761de0(void*);

extern "C" int fn_037b84ec(void*, void*);

namespace {
struct Object {
    char unknown_0[0xB];
    u8 flags;
};
} // namespace

extern "C" void fn_02761878(void* object, void* other) {
    if (fn_037b84ec(object, other) == 0) {
        fn_027617d0(object);
        fn_02761de0(object);
    }
    ((Object*)object)->flags |= 4;
}

typedef int s32;

extern "C" void fn_02761f90(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" s32 data_10127298;

namespace {
struct Fn027618d0Self {
    char unknown_0[0x24];
    char member_24[1];
};

struct Fn027618d0Self2 {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_027618d0(void* object) {
    Fn027618d0Self2 pair;

    fn_02761f90(object);
    pair.second = &data_10263910;
    pair.first = &data_10127298;
    fn_030e9b44(object, static_cast<Fn027618d0Self*>(object)->member_24, &pair.first);
}

extern "C" bool fn_02761b3c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02761b48(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02761b54(void* p) { return false; }

extern "C" bool fn_02761b5c(void* p) { return false; }

extern "C" bool fn_02761b64(void* p) { return true; }

extern "C" bool fn_02761b6c(void* p) { return false; }

extern "C" bool fn_02761b74(void* p) { return true; }

extern "C" int fn_02761b80(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_02761b88(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02761ba8(void*, const void*) { return false; }

extern "C" void fn_02761bb0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
