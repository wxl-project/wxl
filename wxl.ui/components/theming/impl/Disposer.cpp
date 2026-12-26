#include "Disposer.h"

namespace wxl::impl {

namespace {
Disposer* last_ = nullptr;
}

void Disposer::track(Disposer* entry) noexcept {
    assert(entry);
    entry->prev_ = last_;
    last_ = entry;
}

core::module_cleanup Disposer::s_cleanup{&Disposer::disposeAll, core::module_cleanup::cleanup_last};

void Disposer::disposeAll() noexcept {
    Disposer* walker = last_;
    while (walker) {
        walker->dispose();
        walker = walker->prev_;
    }
}

}  // namespace wxl::impl
