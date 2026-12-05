#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"

extern "C" bool fn_0363d024(void* p) { return true; }

extern "C" bool fn_0363d030(void* p) { return true; }

extern "C" void fn_0363d058(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0363d078(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" unsigned char fn_036414cc(void* object) {
    return *(unsigned char*)((char*)object + 249617);
}

extern "C" float fn_03641a6c(void* object) { return *(float*)((char*)object + 249516); }

extern "C" float fn_03641aac(void* object) { return *(float*)((char*)object + 249512); }

extern "C" int fn_0364be58() { return 0; }

extern "C" void fn_0364bec8(void*) {}

extern "C" void fn_0364cb2c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0364cb40(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0364cb54(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_0364cb68(void* memory, void* payload) {
    __schedule_barrier();
    if (!memory) {
        memory = fn_0308e578(sizeof(Context));
        if (!memory)
            return memory;
    }
    Context* context = static_cast<Context*>(memory);
    context->payload = payload;
    context->dispatch = &data_10263910;
    return memory;
}

extern "C" void fn_0364cd44(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char* fn_0364ce50(unsigned char* object) { return object + 12; }

extern "C" void fn_0364ce88(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char* fn_0364cf18(unsigned char* object) { return object + 12; }

extern "C" bool fn_0364cf50(void* p) { return true; }

extern "C" bool fn_0364cf5c(void* p) { return true; }

extern "C" void fn_0364cf84(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char* fn_0364e118(unsigned char* base, unsigned index) {
    if (index < 207) {
        return base + index * 1128;
    }
    return base;
}

extern "C" unsigned char* fn_0364e12c(unsigned char* base, unsigned index) {
    if (index < 3) {
        return base + index * 160;
    }
    return base;
}

extern "C" unsigned char* fn_0364e140(unsigned char* base, unsigned index) {
    if (index < 3) {
        return base + index * 16;
    }
    return base;
}
