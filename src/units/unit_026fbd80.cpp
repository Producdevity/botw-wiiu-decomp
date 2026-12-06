#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_025c21d0(void* object, unsigned flags);

extern "C" void fn_026fad78(void* object, int flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x2b4);
        fn_025c21d0(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void* const data_10119e94[];

extern "C" void* fn_026fadd4(void* p, int index) { return data_10119e94[index]; }

extern "C" void fn_025c2384(int);

extern "C" void fn_026fb104(int value) { fn_025c2384(value); }

extern "C" void fn_025c2408(void*, void*);

extern "C" void fn_026fb108(void* self, void* params) { fn_025c2408(self, params); }

extern "C" unsigned char data_10119f5c[];

extern "C" unsigned char data_10119f70[];

extern "C" unsigned char data_10119f44[];

extern "C" unsigned char data_10119f30[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_025c6c6c(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct Fn026fb114Self {
    unsigned char unknown_0[676];
    void* params[4];
};

extern "C" void fn_026fb114(Fn026fb114Self* self) {
    SafeString key;
    SafeString* k = &key;
    fn_025c6c6c(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_10119f5c;
    if (true) {
        fn_030e9be0(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10119f70;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10119f44;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10119f30;
    }
    fn_030e9be0(self, &self->params[3], k);
}

extern "C" bool fn_026fbfa8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026fc11c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026fc128(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026fc134(void* p) { return false; }

extern "C" bool fn_026fc13c(void* p) { return false; }

extern "C" bool fn_026fc144(void* p) { return true; }

extern "C" bool fn_026fc14c(void* p) { return false; }

extern "C" bool fn_026fc154(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026fc2b8(const void* object) {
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

extern "C" void* fn_026fc2c0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026fc2e0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026fc2e8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_026fc2f4(void* p) { return true; }

extern "C" bool fn_026fc2fc(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b498, data_1048b49c, data_10119e74, Pointer,
                            data_1048b490, data_1048b494, data_10119e54, Pointer, data_10485ed8,
                            data_10486e88, data_10119e44, Pointer, data_10485ed0, data_10486d38,
                            data_10119e34);

extern "C" bool fn_026fc304(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
