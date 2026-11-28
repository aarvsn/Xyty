#pragma once

namespace Xyty::Vulkan {
class ICompletionCheck {
public:
    virtual ~ICompletionCheck() = default;
    virtual void CheckCompletion() = 0;
};
}
