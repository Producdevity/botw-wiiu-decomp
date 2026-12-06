namespace {
struct InferredObject {
    unsigned char unknown_0[108];
    unsigned int value;
};
} // namespace

extern "C" unsigned int fn_034dd414(const InferredObject* object) { return object->value + 168u; }
