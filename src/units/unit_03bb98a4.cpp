typedef signed char s8;

extern "C" void fn_03bb4e28(void*, void*);

namespace {
struct Node {
    char padding_0[8];
    char link[0x15];
    s8 linked;
    char padding_1E[0xF8 - 0x1E];
    void* list;
};
} // namespace

extern "C" void fn_03bb80b4(void* node) {
    Node* self = (Node*)node;
    void* list = self->list;

    if (list != 0) {
        fn_03bb4e28(list, self->link);
    }
    self->linked = 0;
}

namespace {
struct InferredObject {
    unsigned char padding_0[260];
    unsigned int value;
};
} // namespace

extern "C" bool fn_03bb8e60(void* context) {
    const InferredObject* object = static_cast<const InferredObject*>(context);
    return object->value != 0;
}

extern "C" float data_103cc860;

extern "C" void fn_03bb8f44(void* object) { *(float*)((char*)object + 312) = data_103cc860; }

extern "C" void fn_03bb8f54(void* object) { *(float*)((char*)object + 316) = data_103cc860; }

struct Opaque_03bb1598;

extern "C" Opaque_03bb1598* data_1047f05c;

extern "C" signed char fn_03bb4d54(int, void*);

extern "C" void fn_03bb8fdc(void*);

namespace {
struct Manager {
    unsigned char padding_0[64];
    int handle;
};

struct Request {
    unsigned char padding_0[8];
    unsigned char payload[21];
    signed char result;
    signed char failed;
    unsigned char padding_1F[0xF8 - 0x1F];
    int handle;
};
} // namespace

extern "C" void fn_03bb905c(void* object) {
    int handle;

    if (((Request*)object)->handle == 0) {
        handle = ((Manager*)data_1047f05c)->handle;
        ((Request*)object)->handle = handle;
        if (handle == 0) {
            ((Request*)object)->failed = 1;
            return;
        }
    }
    fn_03bb8fdc(object);
    ((Request*)object)->result =
        fn_03bb4d54(((Request*)object)->handle, ((Request*)object)->payload);
}
