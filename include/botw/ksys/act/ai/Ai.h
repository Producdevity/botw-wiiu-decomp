#ifndef BOTW_KSYS_ACT_AI_AI_H
#define BOTW_KSYS_ACT_AI_AI_H

#include "botw/check_size.h"
#include "botw/ksys/act/ai/ActionBase.h"
#include "botw/sead/Buffer.h"

// Ai::Ai(const InitArg&).
extern "C" void* fn_037b7cf0(void* storage, const void* arg);
// Ai::changeChildIdx(int), called with the index narrowed to 16 bits.
extern "C" void fn_037b7cd4(void* ai, unsigned short index);

// Ai::~Ai with the delete flags cleared.
extern "C" void fn_037b7d90(void* ai, unsigned flags);
// Ai::changeChild(const char*, InlineParamPack*).
extern "C" void fn_037b8284(void* ai, const void* name, void* params);
// Ai::isCurrentChild(const SafeString&).
extern "C" bool fn_037b82e8(void* ai, const void* name);

namespace ksys {
namespace act {
namespace ai {

class Ai : public ActionBase {
  public:
    explicit Ai(const InitArg& arg);

    virtual bool checkDerivedRuntimeTypeInfo(const RuntimeTag* type) const;
    virtual const RuntimeTag* getRuntimeTypeInfo() const;
    virtual ~Ai();

    virtual bool isFailed() const;
    virtual bool isFinished() const;
    virtual bool isChangeable() const;

    virtual void calc();

    virtual ActionBase* changeChildLater(const SafeString& name);
    virtual void getParams(ParamNameTypePairs* pairs, bool update_use_count) const;
    virtual int getNumChildren() const { return mChildren.size(); }
    virtual bool initChildren(const AIDefSet& set, sead::Heap* heap);
    virtual ActionBase* getCurrentChild() const;
    virtual ActionType getType() const { return ActionType_AI; }
    virtual bool reenter(ActionBase* other, const SafeString& context);
    virtual void postLeave() { changeChildIdx(InvalidIdx); }
    virtual ActionBase* getChild(int index) const { return mChildren[index]; }
    virtual void getNames(BufferedSafeString* out) const;

    virtual void calc_() {}
    virtual void handlePendingChildChange_();

    void changeChild(const void* name, InlineParamPack* params) { fn_037b8284(this, name, params); }
    bool isCurrentChild(const SafeString& name) { return fn_037b82e8(this, &name); }

    static const unsigned short InvalidIdx = 0xffff;

    void changeChildIdx(int newIdx) { fn_037b7cd4(this, newIdx); }

    unsigned short mChildIdx;
    unsigned short mPrevChildIdx;
    unsigned short mPendingChildIdx;
    unsigned short mNewChildIdx;
    sead::Buffer<ActionBase*> mChildren;
};
BOTW_CHECK_SIZE(Ai, 0x20);

} // namespace ai
} // namespace act
} // namespace ksys

// Guard and slot of Ai's static runtime type info.
extern "C" unsigned data_10485ed8;
extern "C" RuntimeTag data_10486e88;

#endif
