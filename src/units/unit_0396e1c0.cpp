#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/byaml_iter.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_0396b97c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0396b990(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_0396bb54(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_0396bc28(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0396bd5c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char fn_0396bd70(void* p) { return *((unsigned char*)p + 4); }

extern "C" unsigned char fn_0396bd78(void* p) { return *((unsigned char*)p + 5); }

extern "C" unsigned fn_0396bd80(void* p) { return *(unsigned*)((char*)p + 8); }

extern "C" unsigned fn_0396bd88(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" unsigned fn_0396bd90(void* p) { return *(unsigned*)((char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_0396bd98(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(8));
    if (context) {
        context[1] = 0;
        context[0] = 0;
    }
    return context;
}

extern "C" bool fn_0396d5ac(const void* data);

namespace {
struct ByamlHeader {
    unsigned char unknown_0[12];
    unsigned int dataOffset;
};
struct ByamlView {
    const ByamlHeader* header;
    const unsigned char* data;
};
typedef char ByamlViewSize[sizeof(ByamlView) == 8 ? 1 : -1];
} // namespace

extern "C" void* fn_0396bdd8(void* storage, const void* header) {
    if (!storage) {
        storage = fn_0308e578(sizeof(ByamlView));
        if (!storage)
            return storage;
    }
    static_cast<ByamlView*>(storage)->header = static_cast<const ByamlHeader*>(header);
    static_cast<ByamlView*>(storage)->data = 0;
    if (header) {
        if (!fn_0396d5ac(header)) {
            static_cast<ByamlView*>(storage)->header = 0;
            static_cast<ByamlView*>(storage)->data = 0;
        } else {
            const ByamlHeader*& validated = static_cast<ByamlView*>(storage)->header;
            if (validated->dataOffset)
                static_cast<ByamlView*>(storage)->data =
                    reinterpret_cast<const unsigned char*>(validated) + validated->dataOffset;
        }
    }
    return storage;
}

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

namespace {
struct Pair {
    s32 first;
    s32 second;
};
} // namespace

extern "C" void fn_0396be78(void* storage, void* source) {
    void* target;

    target = storage;
    if ((target != 0) || (target = fn_0308e578(8U), ((target == 0) == 0))) {
        ((Pair*)target)->first = (s32)((Pair*)source)->first;
        ((Pair*)target)->second = (s32)((Pair*)source)->second;
    }
}

extern "C" void fn_0396bec8(void* self, int first, int second) {
    if (self != 0 || (self = fn_0308e578(8)) != 0) {
        *(int*)((char*)self + 0) = first;
        *(int*)((char*)self + 4) = second;
    }
}

extern "C" bool fn_0396bf60(const ByamlData* data) { return data->value != 0; }

extern "C" unsigned* fn_0396cf54(unsigned*, unsigned);

extern "C" void fn_0396d03c(void*, void*);

namespace {
struct Root {
    int unknown_0;
    int offset;
};
} // namespace

extern "C" void fn_0396bff0(void** holder, void* arg) {
    unsigned handle;
    Root* root = (Root*)*holder;

    fn_0396cf54(&handle, (unsigned)((char*)root + root->offset));
    fn_0396d03c(&handle, arg);
}

extern "C" void fn_0396c1dc(const ByamlIter* iter, ByamlData* data, const char* key);

extern "C" bool fn_0396c2bc(const ByamlIter* iter, ByamlData* data, const char* key) {
    __schedule_barrier();
    ByamlData value;
    fn_0396c1dc(iter, &value, key);
    fn_0396bf1c(data, &value);
    return fn_0396bf60(data);
}

extern "C" bool fn_0396c300(const ByamlIter* iter, const char** value, const ByamlData* data);

extern "C" bool fn_0396c384(const ByamlIter* iter, const char** value, const char* key) {
    ByamlData data;
    fn_0396cf14(&data);
    if (fn_0396c0c0(iter, &data, key) && data.type != 0xff && fn_0396c300(iter, value, &data))
        return true;
    return false;
}

extern "C" bool fn_0396c42c(const ByamlIter* iter, int* value, const ByamlData* data);

extern "C" bool fn_0396c450(const ByamlIter* iter, int* value, const char* key) {
    ByamlData data;
    fn_0396cf14(&data);
    if (fn_0396c0c0(iter, &data, key) && fn_0396c42c(iter, value, &data))
        return true;
    return false;
}

extern "C" bool fn_0396c4ec(const ByamlIter* iter, int* value, const ByamlData* data);

extern "C" bool fn_0396c540(const ByamlIter* iter, int* value, const char* key) {
    ByamlData data;
    fn_0396cf14(&data);
    if (fn_0396c0c0(iter, &data, key) && fn_0396c4ec(iter, value, &data))
        return true;
    return false;
}

extern "C" bool fn_0396c600(const ByamlIter* iter, float* value, const char* key) {
    ByamlData data;
    fn_0396cf14(&data);
    if (fn_0396c0c0(iter, &data, key) && fn_0396c5dc(iter, value, &data))
        return true;
    return false;
}

extern "C" bool fn_0396c6c8(const ByamlIter* iter, bool* value, const char* key) {
    ByamlData data;
    fn_0396cf14(&data);
    if (fn_0396c0c0(iter, &data, key) && fn_0396c69c(iter, value, &data))
        return true;
    return false;
}

extern "C" void fn_0396c824(const ByamlIter* iter, ByamlData* data, int index);

extern "C" bool fn_0396c904(const ByamlIter* iter, ByamlData* data, int index) {
    __schedule_barrier();
    ByamlData value;
    fn_0396c824(iter, &value, index);
    fn_0396bf1c(data, &value);
    return fn_0396bf60(data);
}

extern "C" bool fn_0396c764(const ByamlIter* iter, ByamlData* data, const char* key);

extern "C" bool fn_0396cb30(const ByamlIter* iter, const char** value, const char* key) {
    ByamlData data;
    fn_0396cf14(&data);
    if (fn_0396c764(iter, &data, key) && fn_0396c300(iter, value, &data))
        return true;
    return false;
}

extern "C" bool fn_0396cbcc(const ByamlIter* iter, int* value, const char* key) {
    ByamlData data;
    fn_0396cf14(&data);
    if (fn_0396c764(iter, &data, key) && fn_0396c42c(iter, value, &data))
        return true;
    return false;
}

extern "C" bool fn_0396cc68(const ByamlIter* iter, int* value, const char* key) {
    ByamlData data;
    fn_0396cf14(&data);
    if (fn_0396c764(iter, &data, key) && fn_0396c4ec(iter, value, &data))
        return true;
    return false;
}

extern "C" bool fn_0396c5dc(const ByamlIter* iter, float* value, const ByamlData* data);

extern "C" bool fn_0396cd04(const ByamlIter* iter, float* value, const char* key) {
    ByamlData data;
    fn_0396cf14(&data);
    if (fn_0396c764(iter, &data, key) && fn_0396c5dc(iter, value, &data))
        return true;
    return false;
}

extern "C" bool fn_0396c69c(const ByamlIter* iter, bool* value, const ByamlData* data);

extern "C" bool fn_0396cda0(const ByamlIter* iter, bool* value, const char* key) {
    ByamlData data;
    fn_0396cf14(&data);
    if (fn_0396c764(iter, &data, key) && fn_0396c69c(iter, value, &data))
        return true;
    return false;
}

extern "C" void fn_0396c948(int, int, int, int);

extern "C" void fn_0396ce88(int value, int index, int count) {
    fn_0396c948(value, 0, index, count);
}

extern "C" void* fn_0396cf14(void* context) {
    if (!context)
        context = fn_0308e578(8);
    if (context) {
        *reinterpret_cast<unsigned char*>(static_cast<unsigned char*>(context) + 4) = 0;
        *static_cast<unsigned*>(context) = 0;
    }
    return context;
}

extern "C" unsigned* fn_0396cf54(unsigned* context, unsigned value1) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(4));
    if (context) {
        context[0] = value1;
    }
    return context;
}

extern "C" int fn_0396cf98(void* object) { return (*(int*)(*(char**)object)) & 0xffffff; }

namespace {
struct InferredObject {
    unsigned int value;
};
} // namespace

extern "C" unsigned int fn_0396cfa8(const InferredObject* object) { return object->value + 4u; }

extern "C" unsigned* fn_0396d0ec(unsigned* context, unsigned value1) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(4));
    if (context) {
        context[0] = value1;
    }
    return context;
}

extern "C" int fn_0396d130(void* object) { return (*(int*)(*(char**)object)) & 0xffffff; }

extern "C" unsigned int fn_0396d140(const InferredObject* object) { return object->value + 4u; }

extern "C" unsigned* fn_0396d1f8(unsigned* context, unsigned value1) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(4));
    if (context) {
        context[0] = value1;
    }
    return context;
}

extern "C" int fn_0396d25c(void* object) {
    int value = *(int*)object;
    return value ? (value + 4) : value;
}

extern "C" bool fn_0396c450(const ByamlIter* iter, int* value, const char* key);

extern "C" void fn_0396d6e0(int* value, const ByamlIter* iter, const char* key) {
    fn_0396c450(iter, value, key);
}

typedef unsigned char u8;

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10346790;

namespace {
struct Instance {
    s32* vtable;
    const u8* table;
};
} // namespace

extern "C" void fn_0396dd90(void* object) {
    Instance* instance;

    instance = (Instance*)object;
    if (instance == 0) {
        instance = (Instance*)fn_0308e578(8U);
    }
    if (instance != 0) {
        instance->table = &data_10263910;
        instance->vtable = &data_10346790;
    }
}

extern "C" s32 data_103467a4;

extern "C" void fn_0396de34(void* object) {
    Instance* instance;

    instance = (Instance*)object;
    if (instance == 0) {
        instance = (Instance*)fn_0308e578(8U);
    }
    if (instance != 0) {
        instance->table = &data_10263910;
        instance->vtable = &data_103467a4;
    }
}

extern "C" s32 data_103467b0;

extern "C" void fn_0396ded8(void* object) {
    Instance* instance;

    instance = (Instance*)object;
    if (instance == 0) {
        instance = (Instance*)fn_0308e578(8U);
    }
    if (instance != 0) {
        instance->table = &data_10263910;
        instance->vtable = &data_103467b0;
    }
}

extern "C" s32 data_103467c4;

extern "C" void fn_0396df24(void* object) {
    Instance* instance;

    instance = (Instance*)object;
    if (instance == 0) {
        instance = (Instance*)fn_0308e578(8U);
    }
    if (instance != 0) {
        instance->table = &data_10263910;
        instance->vtable = &data_103467c4;
    }
}
