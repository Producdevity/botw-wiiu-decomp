#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_100ef430[];

extern "C" unsigned char data_100ef448[];

extern "C" unsigned char data_100ef418[];

extern "C" unsigned char data_100ef464[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02518cd4(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct Fn025d4268Self {
    unsigned char unknown_0[184];
    void* params[4];
};

extern "C" void fn_025d4268(Fn025d4268Self* self) {
    SafeString key;
    SafeString* k = &key;
    fn_02518cd4(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_100ef430;
    if (true) {
        fn_030e9b44(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ef448;
    }
    if (true) {
        fn_030e9b44(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ef418;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ef464;
    }
    fn_030e9be0(self, &self->params[3], k);
}

extern "C" bool fn_025d4484(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025d4490(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025d449c(void* p) { return false; }

extern "C" bool fn_025d44a4(void* p) { return false; }

extern "C" bool fn_025d44ac(void* p) { return true; }

extern "C" bool fn_025d44b4(void* p) { return true; }

extern "C" bool fn_025d44bc(void* p) { return false; }

extern "C" bool fn_025d44c4(void* p) { return false; }

extern "C" bool fn_025d44cc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025d44e4(const void* object) {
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

extern "C" void* fn_025d44ec(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025d450c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025d4514(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bdcc, data_1048bdd0, data_100ef3c0, Pointer,
                            data_1048b668, data_1048b664, data_100ef3b0, Pointer, data_10485ed8,
                            data_10486e88, data_100ef378, Pointer, data_10485ed0, data_10486d38,
                            data_100ef368);

extern "C" bool fn_025d4520(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
