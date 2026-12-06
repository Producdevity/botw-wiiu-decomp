#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0289d338(void*, const void*);

extern "C" unsigned char data_101122d8[];

extern "C" const float data_10112220;

extern "C" void* fn_026c811c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(156);
        if (!storage)
            return storage;
    }
    fn_0289d338(storage, arg);
    *(const void**)((char*)storage + 12) = data_101122d8;
    {
        char* m1 = (char*)storage + 112;
        if (!m1)
            m1 = (char*)fn_0308e578(16);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
            *(unsigned*)(m1 + 12) = 0;
        }
    }
    {
        char* m2 = (char*)storage + 128;
        if (!m2)
            m2 = (char*)fn_0308e578(12);
        if (m2) {
            *(float*)(m2) = data_10112220;
            *(float*)(m2 + 4) = data_10112220;
            *(float*)(m2 + 8) = data_10112220;
        }
    }
    *(unsigned*)((char*)storage + 140) = 0;
    *(unsigned*)((char*)storage + 144) = 0;
    *(unsigned*)((char*)storage + 148) = 0;
    *(unsigned*)((char*)storage + 152) = 0;
    return storage;
}

extern "C" void fn_0289d3e0(void* object, unsigned flags);

extern "C" void fn_026c81e8(void* object, unsigned flags) {
    teardown::destroy<fn_0289d3e0, 0, 0>(object, flags);
}

extern "C" unsigned char data_10112298[];

extern "C" unsigned char data_101122a4[];

extern "C" unsigned char data_101122b4[];

extern "C" unsigned char data_101122c0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0289d7ec(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

struct Fn026c8848Self {
    unsigned char unknown_0[112];
    void* params[4];
};

extern "C" void fn_026c8848(Fn026c8848Self* self) {
    SafeString key;
    SafeString* k = &key;
    fn_0289d7ec(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_10112298;
    if (true) {
        fn_030e9b44(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101122a4;
    }
    if (true) {
        fn_030e9b44(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101122b4;
    }
    if (true) {
        fn_030e9b44(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101122c0;
    }
    fn_030e9b44(self, &self->params[3], k);
}

extern "C" bool fn_026c8a64(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026c8a70(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026c8a7c(void* p) { return false; }

extern "C" bool fn_026c8a84(void* p) { return false; }

extern "C" bool fn_026c8a8c(void* p) { return true; }

extern "C" bool fn_026c8a94(void* p) { return false; }

extern "C" bool fn_026c8a9c(void* p) { return false; }

extern "C" bool fn_026c8aa4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026c8abc(const void* object) {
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

extern "C" void* fn_026c8ac4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026c8ae4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026c8aec(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_026c8af8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_026c8b34(void* p) { return true; }

typedef bool (*Query)(void*);

extern "C" bool fn_026c8b3c(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048c664, data_1048c668, data_10112210, Pointer,
                            data_1048c65c, data_1048c660, data_10112200, Pointer, data_1048b288,
                            data_1048b284, data_101121f0, Token, data_10485ed8, data_10486e88,
                            data_101121e0, Token, data_10485ed0, data_10486d38, data_101121d0);

extern "C" bool fn_026c8b74(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
