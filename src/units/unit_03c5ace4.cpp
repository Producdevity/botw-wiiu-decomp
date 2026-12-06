#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/owned_list.h"

extern "C" void* fn_03c44844(void* p) { return (char*)p + 680; }

extern "C" void* fn_03c44950(void* p) { return (char*)p + 688; }

extern "C" void* fn_03c44ae0(void* p) { return (char*)p + 824; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03c18c48(void*, void*);

extern "C" void fn_03c44c2c(void* arg0, unsigned arg1) {
    const unsigned flags = arg1;
    if (arg0 != 0) {
        fn_03c18c48(arg0, 0);
        if (flags & 1) {
            fn_0308e6d0(arg0);
        }
    }
}

extern "C" void fn_03c41d38(void*, void*);

extern "C" void fn_03c44d6c(void* self, int flags) {
    int valid = self != 0;
    if (valid) {
        fn_03c41d38(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" void fn_03c457c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct InferredInner {
    unsigned char unknown_0[8];
    unsigned short value;
};

struct InferredObject {
    unsigned char unknown_0[8];
    InferredInner* inner;
};
} // namespace

extern "C" unsigned short fn_03c457dc(const InferredObject* object) { return object->inner->value; }

extern "C" void fn_03c457e8(void* p, unsigned char v) { *((unsigned char*)p + 16) = v; }

extern "C" bool fn_03c457f0(void* object) {
    return (*(unsigned char*)(*(char**)((char*)object + 8) + 10)) != 0;
}

extern "C" bool fn_03c45804(void* object) {
    return (*(unsigned short*)(*(char**)((char*)object + 8) + 8)) == 0;
}

extern "C" int fn_03c45ca4() { return 0; }

namespace {
struct Node {
    char unknown_0[0xC];
    int offset;
};

struct Owner {
    char unknown_0[8];
    Node* node;
};
} // namespace

extern "C" void* fn_03c46fcc(void* owner) {
    Node* node = static_cast<Owner*>(owner)->node;
    if (node != 0) {
        return (char*)node + node->offset;
    }
    return node;
}

namespace {
struct Inner {
    char unknown_0[0xA];
    unsigned short value;
};
struct InnerValueSource {
    char unknown_0[8];
    Inner* inner;
};
} // namespace

extern "C" unsigned short fn_03c46fe4(void* self) {
    Inner* inner = static_cast<InnerValueSource*>(self)->inner;
    if (inner != 0) {
        return inner->value;
    }
    return 0;
}

extern "C" bool fn_03c47090(const unsigned char* left, const unsigned char* right) {
    for (unsigned int index = 0; index < 28; ++index) {
        if (left[index] != right[index])
            return false;
        if (left[index] == 0)
            break;
    }
    return true;
}

extern "C" int fn_03c4766c(void* object) {
    int value = *(int*)((char*)object + 28);
    return value ? (value + 12) : value;
}

extern "C" void fn_03c4796c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03c47f88(const unsigned char* left, const unsigned char* right) {
    for (unsigned int index = 0; index < 32; ++index) {
        if (left[index] != right[index])
            return false;
        if (left[index] == 0)
            break;
    }
    return true;
}

extern "C" void fn_03c49a34(void*, unsigned);

extern "C" void fn_03c480fc(void* object, unsigned int flags) {
    if (object != 0) {
        fn_03c49a34(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_03c55a60(int);

extern "C" void fn_03c48670(int value) { fn_03c55a60(value + 184); }

namespace {
struct Buffer {
    unsigned char* bytes;
    const void* dispatch;
    int capacity;
};
} // namespace

extern "C" void fn_03c48cf4(const void* receiver) {
    const Buffer* buffer = static_cast<const Buffer*>(receiver);
    unsigned char* bytes = buffer->bytes;
    const int length = buffer->capacity;
    bytes[length - 1] = 0;
}

extern "C" bool fn_03c48f4c(const unsigned char* left, const unsigned char* right) {
    for (unsigned int index = 0; index < 8; ++index) {
        if (left[index] != right[index])
            return false;
        if (left[index] == 0)
            break;
    }
    return true;
}

extern "C" void fn_03c4923c(void* object, unsigned int flags) {
    if (object != 0) {
        fn_03c49a34(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_03c49d20(void* p) { return false; }

extern "C" int fn_03c49d28(void* object) {
    int value = *(int*)((char*)object + 124);
    return value ? (value + 12) : value;
}

namespace {

struct Container {
    unsigned char unknown_0[16];
    OwnedList list;
};

} // namespace

extern "C" void fn_03c0e68c(OwnedList* list, OwnedListNode* node);

extern "C" void fn_03c49ea8(void* raw, OwnedListNode* node) {
    Container* container = static_cast<Container*>(raw);
    fn_03c0e68c(&container->list, node);
    node->owner = 0;
}

extern "C" bool fn_03c4ae98(void* p) { return false; }

extern "C" unsigned fn_03c4be90(void* p) { return *(unsigned*)((char*)p + 180); }

extern "C" int fn_03c51dc8(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 48);
}

extern "C" int fn_03c51dd8(int value, void* object) { return *(int*)object; }

extern "C" int fn_03c51de0(int value, void* object) { return *(int*)((char*)object + 4); }

extern "C" int fn_03c51de8(int value, int index) { return index + 8; }

extern "C" int fn_03c51df0(int value, void* object) { return *(int*)((char*)object + 44); }

extern "C" void* fn_03c51df8(int value, void* object, int index) {
    return *(char**)((char*)object + 44) + (index << 5);
}

extern "C" int fn_03c51e08(int value, void* object) { return *(int*)((char*)object + 48); }

extern "C" unsigned char fn_03c51ee0(int value, void* object) {
    return *(unsigned char*)((char*)object + 64);
}

extern "C" int data_1047f478;

extern "C" void fn_03c540c8(int value) { data_1047f478 = value; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void fn_03c55824(void* object) {
    void* self = object;
    if (self != 0 || (self = fn_0308e578(8)) != 0) {
        *(char*)((char*)self + 0) = 0;
        *(char*)((char*)self + 1) = 0;
        *(int*)((char*)self + 4) = 0;
    }
}

extern "C" void fn_03c55dbc(int value, void* object) { *(unsigned short*)object = 0; }
