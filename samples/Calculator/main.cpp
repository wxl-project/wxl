#include "Calc.h"

using namespace wxl;

namespace presets {
    using namespace wxl::dsl;

    // Лампа сцены: сверху и немного слева — 105°, если считать от горизонтали
    // против часовой стрелки, — и поднята на 50° над поверхностью; тёплый
    // ключевой свет и холодноватый фоновый. В разметке заданы только альбедо
    // поверхностей, все тени и блики из них выводятся в compile-time по формулам
    // освещения.
    constexpr Light lamp {
        Direction::from_angles(105, 50),
        rgb(255, 246, 232),
        rgb(140, 146, 168)
    };

    // Тона освещённой панели: под лампой, на полпути и у края градиента.
    struct Glow {
        Color centre, mid, edge;
    };

    constexpr double glowRadius = 1.3;

    // Панель под лампой на высоте height (в радиусах градиента): фоновый
    // свет ровный, ключевой спадает от проекции лампы к краю.
    consteval Glow glow(Color albedo, double lampHeight) {
        return {
            Relief::under(albedo, lamp, 0.0, lampHeight),
            Relief::under(albedo, lamp, 0.5 * glowRadius, lampHeight),
            Relief::under(albedo, lamp, glowRadius, lampHeight),
        };
    }

    // Общий стиль для шрифтового оформления LCD-экрана калькулятора
    auto const lcdDisplay = Preset {
        fontFamily = FontFamily{u"Assets/digitalism.ttf#Digitalism"},
        foreground = Template<SolidColorBrush>{rgb(44, 58, 28)},
        hAlign.stretch,
        textAlignment.right,
        FontWeight {600},
        HaloEffect {
            color = rgb(92, 138, 32),
            blurRadius = 14.0f
        },
    };

    // Альбедо табло: подсвеченный изнутри экран, лампа над ним стоит вдвое
    // выше и светит ровнее. Панель клавиш -- ровный тёмно-серый пластик,
    // темнее графитовых клавиш.
    constexpr Glow lcdGlow = glow(rgb(208, 220, 170), 2.0);

    // Шаблон фона панели: кисть строится при применении
    Template<RadialGradientBrush> lcdBackground {
        center = Point{0.33f, 0.33f},
        gradientOrigin = {0.33f, 0.33f},
        radiusX = glowRadius,
        radiusY = glowRadius,
        Template<GradientStop>{lcdGlow.centre, offset = 0.0},
        Template<GradientStop>{lcdGlow.mid, offset = 0.5},
        Template<GradientStop>{lcdGlow.edge, offset = 1.0},
    };

    constexpr Color panel = rgb(50, 52, 56);

    // Кант для псевдообъёма: блик слева сверху, тень справа снизу. Рисует его
    // композитор поверх собственной обводки элемента.
    constexpr Color rimLight = rgba(255, 255, 255, 0.46);
    constexpr Color rimShade = rgba(52, 52, 52, 0.55);

    // Раскладка клавиши — скругление, отступ
    // и растяжение содержимого. Вид клавиши даёт Button3DEffect.
    Preset keyLayout {
        CornerRadius {9},
        Padding {1},
        horizontalContentAlignment = hAlign.stretch,
        verticalContentAlignment = vAlign.stretch,
    };

    Preset button3DEffect {
        pressDivesLamp = false,
        pressFlashes = true,
        pressMovesLabel = true,
        pressShades = true,
    };
 }

using calculator::Calc;

wxl::Teardown wxl_launched() {
    using namespace wxl::dsl;

    // В простейших сценариях объекты типа Calc или отдельные
    // observable<T> можно оформлять в виде глобальных переменых и
    // не обслуживать время жизни динамически созданных объектов-моделей.
    //
    // В этом примере сценарий простейший, но принцип показан общий.

    // Модель, ссылочная семантика, подсчёт ссылок
    auto const calcKeeper = Calc::create();

    // Голый указатель для дешевого захвата
    Calc * calc = calcKeeper.get();

    // Три вида клавиш: чернила и материал, остальное -- свет и форма по
    // умолчанию эффекта. Нажатие: вспышка пятна, знак и лицо уходят вниз и
    // вправо, клавиша темнеет; лампа пятна не ныряет.
    Button3DEffect numericKey{
        foreground = rgb(237, 239, 242),
        background = rgb(68, 72, 79),
        presets::button3DEffect,
    };

    Button3DEffect actionKey{
        foreground = rgb(204, 217, 245), 
        background = rgb(48, 68, 116),
        presets::button3DEffect,
    };

    Button3DEffect terminalKey{
        foreground = rgb(255, 227, 180), 
        background = rgb(176, 98, 30),
        presets::button3DEffect,
    };

    auto selectButtonEffect = [&](char16_t key) {
        return calculator::isNumeric(key)  ? numericKey
             : calculator::isTerminal(key) ? terminalKey
                                           : actionKey;
    };

    // Декларативное описание всего интерфейса в рамках единого C++ выражения
    auto mainWindow = CompositionWindow {
        title = u"WXL Calculator",
        minSize = {320, 420}, 
        darkFrame = true,

        // Корпус — сама сетка клавиш: фон, кант и фокус надеты прямо на неё.
        content = Grid {
            requestedTheme = ElementTheme::Dark,
            BevelEffect{presets::rimLight, presets::rimShade, strokeThickness = 2.0f},
            isTabStop = true,
            background = SolidColorBrush {color = presets::panel},
            CornerRadius {6},
            Padding {16},
            rowSpacing = 12,
            columnSpacing = 12,
            RowDefinitions<u"auto,*,*,*,*,*">,
            ColumnDefinitions<u"*,*,*,*">,

            // Перехват текстового ввода символов
            onCharacterReceived += [calc](Object const&, CharacterReceivedRoutedEventArgs& args) {
                args.handled(calc->press(args.character()));
            },

            // Перехват системных горячих клавиш до стандартного роутинга диалогов WinUI
            onPreviewKeyDown += [calc](Object const&, KeyRoutedEventArgs& args) {
                switch (args.key()) {
                    case VirtualKey::Enter:  calc->press(u'='); break;
                    case VirtualKey::Escape: calc->press(u'C'); break;
                    default: return;
                }
                args.handled(true);
            },

            onLoaded += [](Grid const& keypad) { keypad.focus(FocusState::Programmatic); },

            // Табло: вдавлено тем же кантом с цветами в обратном порядке, поверх
            // тёмной обводки самого элемента.
            Border {
                row = 0,
                columnSpan = 4,
                background = presets::lcdBackground,
                borderBrush = rgba(51, 51, 51, 0.753),
                BorderThickness {4},
                BevelEffect {presets::rimShade, presets::rimLight},
                CornerRadius {10},
                Padding {14, 8, 14, 0},
                Margin {0, 4, 0, 12},

                Grid {
                    RowDefinitions<u"auto,*">,

                    // Верхняя строка: текущее выражение (формула)
                    TextBlock {
                        presets::lcdDisplay,
                        row = 0,
                        fontSize = 28,
                        CharacterSpacing {100},
                        text = BindOutput{calc->expression},
                    },

                    // Нижняя строка: главное табло (число)
                    TextBlock {
                        presets::lcdDisplay,
                        row = 1,
                        Margin {0, 8, 0, -4},
                        fontSize = 64,
                        textWrapping.wrap,
                        CharacterSpacing {75},
                        text = BindOutput{calc->display},
                    },
                },
            },

            // Генерация сетки кнопок через compile-time фолд над строковым литералом
            [&](iterate<u"C÷×√"
                        u"789-"
                        u"456+"
                        u"123%"
                        u"±0.="> key) {
                return Button {
                    presets::keyLayout,
                    selectButtonEffect(key.value),
                    hAlign.stretch, vAlign.stretch,
                    row = key.index / 4 + 1,
                    column = key.index % 4,
                    onClick += [calc, symbol = key.value] { calc->press(symbol); },

                    content = TextBlock {
                        key.text(),
                        fontSize = 22,
                        hAlign.center,
                        vAlign.center,
                    },
                };
            },
        },
    };

    auto appWindow = mainWindow.appWindow();
    appWindow.resize({420, 560});
    mainWindow.activate();

    // Продлеваем жизнь модели
    return [calcKeeper](TeardownReason) {};
}
