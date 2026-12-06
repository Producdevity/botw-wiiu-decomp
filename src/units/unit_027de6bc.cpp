#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10134d2c[];

extern "C" const float data_10134bdc;

extern "C" void* fn_027dd890(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(72);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10134d2c;
    {
        char* m1 = (char*)storage + 32;
        if (!m1)
            m1 = (char*)fn_0308e578(24);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
            *(unsigned*)(m1 + 12) = 0;
            *(unsigned*)(m1 + 16) = 0;
            *(unsigned*)(m1 + 20) = 0;
        }
    }
    *(unsigned char*)((char*)storage + 56) = 0;
    *(unsigned char*)((char*)storage + 57) = 0;
    {
        char* m2 = (char*)storage + 60;
        if (!m2)
            m2 = (char*)fn_0308e578(12);
        if (m2) {
            *(float*)(m2) = data_10134bdc;
            *(float*)(m2 + 4) = data_10134bdc;
            *(float*)(m2 + 8) = data_10134bdc;
        }
    }
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027dd95c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027dd9b0(void* p) { return true; }

typedef int s32;

extern "C" void fn_027ddc70(void*, void*);

extern "C" void fn_027ddca0(void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_10134c58;

extern "C" void fn_027ddcb8(void* object) {
    fn_027ddc70(object, 0);
    fn_027ddca0(object);
    fn_037b8284(object, &data_10134c58, 0);
}

extern "C" unsigned char data_10134d00[];

extern "C" unsigned char data_10134cd8[];

extern "C" unsigned char data_10134ccc[];

extern "C" unsigned char data_10134cbc[];

extern "C" unsigned char data_10134cec[];

extern "C" unsigned char data_10134d10[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct OctarockServiceHideWait {
    unsigned char unknown_0[32];
    void* params[6];
};

extern "C" void fn_027de5c8(OctarockServiceHideWait* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10134d00;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10134cd8;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10134ccc;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10134cbc;
    }
    if (true) {
        fn_030e9be0(self, &self->params[3], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10134cec;
    }
    if (true) {
        fn_030e9be0(self, &self->params[4], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10134d10;
    }
    fn_030e9be0(self, &self->params[5], &key);
}

extern "C" bool fn_027de9f0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027de9fc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027dea08(void* p) { return false; }

extern "C" bool fn_027dea10(void* p) { return false; }

extern "C" bool fn_027dea18(void* p) { return true; }

extern "C" bool fn_027dea20(void* p) { return false; }

extern "C" bool fn_027dea28(void* p) { return false; }

extern "C" bool fn_027dea30(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027dea48(const void* object) {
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

extern "C" void* fn_027dea50(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027dea70(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027dea78(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cf50, data_1048cf4c, data_10134b9c, Token,
                            data_10485ed8, data_10486e88, data_10134b8c, Token, data_10485ed0,
                            data_10486d38, data_10134b7c);

extern "C" bool fn_027deafc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
