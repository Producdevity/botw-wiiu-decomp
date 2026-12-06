#include "botw/heap_manager.h"

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_02d493ac(void* storage);

extern "C" const unsigned char data_101e486c[];

extern "C" void* data_10463f38;

extern "C" Disposer* data_10463f3c;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_101e486c;
    }
};
} // namespace

extern "C" void* fn_02d495d8(void* heap) {
    if (data_10463f38 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x364, heap, 4));
        data_10463f3c = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_02d493ac(instance);
        }
        data_10463f38 = instance;
    }
    return data_10463f38;
}

extern "C" void fn_02d46138(void* object, unsigned flags);

extern "C" void fn_02d461cc(void* object, unsigned flags);

extern "C" void fn_02d46234(void* object, unsigned flags);

extern "C" void fn_02d4655c(void* object, unsigned flags);

extern "C" void fn_02d46604(void* object, unsigned flags);

extern "C" void fn_02d468f8(void* object, unsigned flags);

extern "C" void fn_02d46bbc(void* object, unsigned flags);

extern "C" void fn_02d46c64(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

struct Opaque_02d49678 {
    unsigned char unknown_0[20];
    unsigned char base_14[4];
    unsigned char base_18[4];
    unsigned char base_1c[4];
    unsigned char base_20[4];
    unsigned char base_24[4];
    unsigned char base_28[4];
    unsigned char base_2c[4];
    unsigned char unknown_30[4];
    unsigned char handle_34[4];
    unsigned char unknown_38[8];
    unsigned char handle_40[4];
};

extern "C" void fn_02d49678(Opaque_02d49678* self, unsigned flags) {
    if (self) {
        fn_0378da14(self->handle_40);
        fn_0378da14(self->handle_34);
        fn_02d46c64(self->base_2c, 2);
        fn_02d46bbc(self->base_28, 2);
        fn_02d468f8(self->base_24, 2);
        fn_02d46604(self->base_20, 2);
        fn_02d4655c(self->base_1c, 2);
        fn_02d46234(self->base_18, 2);
        fn_02d46138(self->base_14, 2);
        fn_02d461cc(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" void fn_0378dc60(int value, int result);

extern "C" void fn_02d497bc(int value, int index) { fn_0378dc60(value + 64, index); }

struct ResourceHolder {
    char unknown_0[0x30];
    void* resource;
};

extern "C" void* data_1047c244;

extern "C" void fn_0378f2d4(void* manager, void* resource, int flags);

extern "C" void* fn_02d497c4(ResourceHolder* holder) {
    void* resource = holder->resource;
    if (resource != 0) {
        fn_0378f2d4(data_1047c244, resource, 0);
        return holder->resource;
    }
    return 0;
}

namespace {
struct State {
    unsigned char unknown_0[4896];
    unsigned value;
};
struct Object {
    unsigned char unknown_0[48];
    State* state;
};
} // namespace

extern "C" void fn_02d498f4(Object* object, unsigned value) {
    if (object->state)
        object->state->value = value;
}

namespace {
struct InferredObject {
    unsigned char unknown_0[100];
    float value;
};
} // namespace

extern "C" int fn_02d49994(const void* context) {
    const InferredObject* object = static_cast<const InferredObject*>(context);
    return static_cast<int>(object->value);
}

extern "C" float fn_02d49dc0(void* context) {
    const unsigned char* bytes = static_cast<const unsigned char*>(context);
    return *reinterpret_cast<const float*>(bytes + 104);
}

extern "C" float fn_02d49e4c(void* p) { return *(float*)((char*)p + 108); }

extern "C" void fn_02d49e88(void* object, float x) {
    char* value = *(char**)((char*)object + 48);
    if (value) {
        *(float*)(value + 4900) = x;
    }
}

extern float data_101e4818;

extern "C" float fn_02d49e9c(void* context) {
    unsigned char* bytes = static_cast<unsigned char*>(context);
    void* value = *reinterpret_cast<void**>(bytes + 48);
    if (value != 0) {
        const unsigned char* object = static_cast<const unsigned char*>(value);
        return *reinterpret_cast<const float*>(object + 4900);
    }
    return data_101e4818;
}

extern "C" unsigned fn_02d4a1f0(void* p) { return *(unsigned*)((char*)p + 48); }
