#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_028b16d4(void* object, unsigned flags);

extern "C" void fn_028ab5e4(void* object, unsigned flags) {
    teardown::destroy<fn_028b16d4, 0, 0>(object, flags);
}

extern "C" unsigned char data_10154c4c[];

extern "C" unsigned char data_10154c34[];

extern "C" unsigned char data_10154c2c[];

extern "C" unsigned char data_10154c40[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_028b1a38(void*);

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" void fn_030ea084(void*, void*, void*);

struct Fn028ab6fcSelf {
    unsigned char unknown_0[312];
    void* params[4];
};

extern "C" void fn_028ab6fc(Fn028ab6fcSelf* self) {
    SafeString key;
    SafeString* k = &key;
    fn_028b1a38(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_10154c4c;
    if (true) {
        fn_030e9c7c(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10154c34;
    }
    if (true) {
        fn_030e9c7c(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10154c2c;
    }
    if (true) {
        fn_030ea03c(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10154c40;
    }
    fn_030ea084(self, &self->params[3], k);
}

extern "C" bool fn_028abba8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028abbb4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028abbc0(void* p) { return false; }

extern "C" bool fn_028abbc8(void* p) { return false; }

extern "C" bool fn_028abbd0(void* p) { return true; }

extern "C" bool fn_028abbd8(void* p) { return false; }

extern "C" bool fn_028abbe0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028abbf8(const void* object) {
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

extern "C" void* fn_028abc00(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028abc20(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028abc28(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_028abc34(void* p) { return (char*)p + 64; }

extern "C" bool fn_028abc5c(void* p) { return true; }

extern "C" void* fn_028abc68(void* p) { return (char*)p + 104; }

namespace {

struct Object {
    char unknown_0[104];
    float vector[3];
    char unknown_74[72];
    float result;
};

} // namespace

extern "C" float fn_03c6fcf0(const float* vector);

extern "C" void fn_028abc70(Object* p, const float* vector) {
    p->vector[0] = vector[0];
    p->vector[1] = vector[1];
    p->vector[2] = vector[2];
    p->result = fn_03c6fcf0(vector);
}

extern "C" void fn_028abcbc(void* p, float v) { *(float*)((char*)p + 136) = v; }

extern "C" void fn_028abcc4(void* p, const void* q) {
    *(float*)((char*)p + 116) = *(const float*)((const char*)q + 0);
    *(float*)((char*)p + 120) = *(const float*)((const char*)q + 4);
    *(float*)((char*)p + 124) = *(const float*)((const char*)q + 8);
}

extern "C" unsigned char fn_028abd38(void* p) { return *((unsigned char*)p + 128); }

typedef bool (*Query)(void*);

extern "C" bool fn_028abd40(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[111])(p);
}

extern "C" float fn_028abd74(void* p) { return *(float*)(*(char**)((char*)p + 36) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048dac8, data_1048dacc, data_10154c18, Pointer,
                            data_1048dac0, data_1048dac4, data_10154c08, Pointer, data_10488fc8,
                            data_1048c144, data_10154bf8, Token, data_10485ed8, data_10486e88,
                            data_10154be8, Token, data_10485ed0, data_10486d38, data_10154bd8);

extern "C" bool fn_028abd84(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
