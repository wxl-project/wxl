#pragma once

// What the theming component must let go of before the runtime goes: boxed
// values that must not outlive the WinRT objects that made them. The instances
// are static and enlist at construction; the cleanup at the end of wxl's entry
// point calls dispose() on each, the last enlisted first.

#include "core.h"

namespace wxl::impl {

class Disposer : core::noncopyable
{
protected:
    /// Adds an entry to the list the cleanup walks. Called by the constructor
    /// of the instance: the list holds raw pointers, and nothing may destroy
    /// an entry before the cleanup has run.
    static void track(Disposer* entry) noexcept;

    /// Lets go of what must be gone before the runtime is shut down: called
    /// once, at the end of wxl's entry point.
    virtual void dispose() noexcept = 0;

private:
    static void disposeAll() noexcept;

    Disposer* prev_{};

    static core::module_cleanup s_cleanup;
};

}  // namespace wxl::impl
