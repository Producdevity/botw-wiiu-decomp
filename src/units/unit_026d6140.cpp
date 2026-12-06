#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_026d6600(void* object, unsigned flags);

extern "C" void fn_026d5b90(void* object, unsigned flags) {
    teardown::destroy<fn_026d6600, 0, 0>(object, flags);
}

extern "C" unsigned char data_10114414[];

extern "C" unsigned char data_101143f4[];

extern "C" unsigned char data_10114404[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_026d6fbc(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_026d5ddc(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_026d6fbc(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_10114414;
            fn_030e9b44(self, (char*)self + 76, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_101143f4;
        }
        fn_030e9be0(self, (char*)self + 80, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10114414;
        key.string = (const char*)data_10114404;
    }
    fn_030e9be0(self, (char*)self + 84, &key);
}

extern "C" int fn_026d5e78(void*);

extern "C" int fn_026d5eb4(void*);

extern "C" int fn_02957ee8(void*, void*, float);

namespace {
struct Object {
    void* owner;
    char unknown_4[0x4C];
    float* limit;
};
} // namespace

extern "C" unsigned char fn_026d5fd4(void* object) {
    if (fn_026d5e78(object) != 0) {
        int result = 1;
        void* owner = ((Object*)object)->owner;
        float* limitPtr = ((Object*)object)->limit;
        float limit = *limitPtr;
        if (fn_02957ee8(owner, 0, limit) == 0 || fn_026d5eb4(object) == 0) {
            result = 0;
        }
        return result;
    }
    return 0;
}

extern "C" const float data_101143e0;

extern "C" bool fn_026d6064(char* self) {
    int offset = 88;
    char* field = self + offset;
    float value = *(float*)field;
    return !(value > data_101143e0);
}

extern "C" bool fn_026d6368(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026d6374(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026d6380(void* p) { return false; }

extern "C" bool fn_026d6388(void* p) { return false; }

extern "C" bool fn_026d6390(void* p) { return true; }

extern "C" bool fn_026d6398(void* p) { return false; }

extern "C" bool fn_026d63a0(void* p) { return false; }

extern "C" bool fn_026d63a8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026d63c0(const void* object) {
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

extern "C" void* fn_026d63c8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026d63e8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026d63f0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c708, data_1048c70c, data_101143c0, Pointer,
                            data_1048c700, data_1048c704, data_101143b0, Pointer, data_10485ed8,
                            data_10486e88, data_101143a0, Pointer, data_10485ed0, data_10486d38,
                            data_10114390);

extern "C" bool fn_026d63fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
