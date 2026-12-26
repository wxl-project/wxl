#include "ThemeKey.h"

#include "Box.h"
#include "impl/Disposer.h"

namespace wxl {

class ThemeKey::Impl : public impl::Disposer
{
public:
    explicit Impl(char16_t const* strKey) noexcept : strKey_{strKey} { track(this); }

    void dispose() noexcept override { objKey_ = std::nullopt; }

    const Object& objKey() const {
        if (!objKey_) [[unlikely]]
            objKey_ = boxValue(strKey_);
        return *objKey_;
    }

private:
    char16_t const* strKey_;
    mutable core::nullable<Object> objKey_;
};

const Object& ThemeKey::objKey() const {
    return impl_->objKey();
}

namespace impl::button {
ThemeKey::Impl BackgroundPointerOver{u"ButtonBackgroundPointerOver"};
ThemeKey::Impl BackgroundPressed{u"ButtonBackgroundPressed"};
ThemeKey::Impl ForegroundPointerOver{u"ButtonForegroundPointerOver"};
ThemeKey::Impl ForegroundPressed{u"ButtonForegroundPressed"};
ThemeKey::Impl BorderBrushPointerOver{u"ButtonBorderBrushPointerOver"};
ThemeKey::Impl BorderBrushPressed{u"ButtonBorderBrushPressed"};
}  // namespace impl::button

ThemeKey ButtonThemeKeys::BackgroundPointerOver{&impl::button::BackgroundPointerOver};
ThemeKey ButtonThemeKeys::BackgroundPressed{&impl::button::BackgroundPressed};
ThemeKey ButtonThemeKeys::ForegroundPointerOver{&impl::button::ForegroundPointerOver};
ThemeKey ButtonThemeKeys::ForegroundPressed{&impl::button::ForegroundPressed};
ThemeKey ButtonThemeKeys::BorderBrushPointerOver{&impl::button::BorderBrushPointerOver};
ThemeKey ButtonThemeKeys::BorderBrushPressed{&impl::button::BorderBrushPressed};

}  // namespace wxl
