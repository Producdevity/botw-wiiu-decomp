namespace {
struct InferredInner {
    unsigned char unknown_0[32];
    unsigned int value;
};

struct InferredObject {
    unsigned char unknown_0[44];
    InferredInner* inner;
};
} // namespace

extern "C" unsigned int fn_03f80b0c(const InferredObject* object) { return object->inner->value; }
