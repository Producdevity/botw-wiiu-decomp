#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02549c4c(void* storage, const void* arg);

extern "C" unsigned char data_10173b00[];

extern "C" const float data_10173a88;

extern "C" void* fn_0297f784(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(92);
        if (!storage)
            return storage;
    }
    fn_02549c4c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10173b00;
    {
        char* m1 = (char*)storage + 60;
        if (!m1)
            m1 = (char*)fn_0308e578(16);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
            *(unsigned*)(m1 + 12) = 0;
        }
    }
    *(unsigned char*)((char*)storage + 76) = 0;
    {
        char* m2 = (char*)storage + 80;
        if (!m2)
            m2 = (char*)fn_0308e578(12);
        if (m2) {
            *(float*)(m2) = data_10173a88;
            *(float*)(m2 + 4) = data_10173a88;
            *(float*)(m2 + 8) = data_10173a88;
        }
    }
    return storage;
}

extern "C" void fn_02549cb8(void* object, unsigned flags);

extern "C" void fn_0297f844(void* object, unsigned flags) {
    teardown::destroy<fn_02549cb8, 0, 0>(object, flags);
}

extern "C" unsigned char data_10173aa0[];

extern "C" unsigned char data_10173a94[];

extern "C" unsigned char data_10173aac[];

extern "C" unsigned char data_10173ab8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02549d1c(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

struct Fn0297fabcSelf {
    unsigned char unknown_0[60];
    void* params[4];
};

extern "C" void fn_0297fabc(Fn0297fabcSelf* self) {
    SafeString key;
    SafeString* k = &key;
    fn_02549d1c(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_10173aa0;
    if (true) {
        fn_030e9be0(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10173a94;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10173aac;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10173ab8;
    }
    fn_030e9d18(self, &self->params[3], k);
}

extern "C" bool fn_02980044(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_029801b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_029801c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_029801d0(void* p) { return false; }

extern "C" bool fn_029801d8(void* p) { return false; }

extern "C" bool fn_029801e0(void* p) { return true; }

extern "C" bool fn_029801e8(void* p) { return false; }

extern "C" bool fn_029801f0(void* p) { return false; }

extern "C" bool fn_029801f8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0298035c(const void* object) {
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

extern "C" void* fn_02980364(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02980384(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0298038c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048e2e8, data_1048e2ec, data_10173a78, Pointer,
                            data_1048b878, data_1048b87c, data_10173a68, Pointer, data_1048b854,
                            data_1048b850, data_10173a58, Token, data_10485ed8, data_10486e88,
                            data_10173a48, Token, data_10485ed0, data_10486d38, data_10173a38);

extern "C" bool fn_02980398(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
