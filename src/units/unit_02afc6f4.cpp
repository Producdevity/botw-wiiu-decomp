namespace {
struct InferredVector {
    float x;
    float y;
    float z;
};
struct InferredInner {
    unsigned char unknown_0[108];
    float x;
    float y;
    float z;
};
struct InferredObject {
    unsigned char unknown_0[4];
    InferredInner* inner;
};
} // namespace

extern "C" void fn_02afc640(void* context, const void* valueContext) {
    InferredObject* object = static_cast<InferredObject*>(context);
    const InferredVector* value = static_cast<const InferredVector*>(valueContext);
    InferredInner* inner = object->inner;
    if (!inner)
        return;
    inner->x = value->x;
    inner->y = value->y;
    inner->z = value->z;
}

extern "C" unsigned char data_10549fec[];

extern "C" void* fn_02afc950() { return data_10549fec; }

extern "C" void* fn_02afc95c() { return data_10549fec; }
