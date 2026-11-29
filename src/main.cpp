#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/CCDirector.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>

using namespace geode::prelude;

// IDs internos de objetos en Geometry Dash para los orbes
constexpr int GREEN_ORB_ID = 1022;
constexpr int BLACK_ORB_ID = 1333;
constexpr int PURPLE_ORB_ID = 141;

// Ventana emergente del menú de Swift Click
class SwiftClickPopup : public geode::Popup<> {
protected:
    CCMenuItemToggler* m_mainToggle = nullptr;
    CCMenuItemToggler* m_greenToggle = nullptr;
    CCMenuItemToggler* m_blackToggle = nullptr;
    CCMenuItemToggler* m_purpleToggle = nullptr;
    TextInput* m_clicksInput = nullptr;

    bool setup() override {
        this->setTitle("Swift Click Menu");

        auto winSize = m_mainLayer->getContentSize();
        float startY = winSize.height - 60.f;
        float leftX = 35.f;

        // 1. Interruptor con tilde verde: Swift Click
        m_mainToggle = CCMenuItemToggler::createWithStandardSprites(
            this, menu_selector(SwiftClickPopup::onToggleMain), 0.75f
        );
        m_mainToggle->toggle(Mod::get()->getSettingValue<bool>("enabled"));
        m_mainToggle->setPosition({ leftX, startY });
        m_buttonMenu->addChild(m_mainToggle);

        auto mainLabel = CCLabelBMFont::create("Swift Click", "bigFont.fnt");
        mainLabel->setScale(0.55f);
        mainLabel->setAnchorPoint({ 0.f, 0.5f });
        mainLabel->setPosition({ leftX + 22.f, startY });
        m_mainLayer->addChild(mainLabel);

        // 2. Lugar para poner cuántos clics hacer en un frame
        float row2Y = startY - 38.f;
        auto clicksLabel = CCLabelBMFont::create("Clics por frame:", "goldFont.fnt");
        clicksLabel->setScale(0.55f);
        clicksLabel->setAnchorPoint({ 0.f, 0.5f });
        clicksLabel->setPosition({ leftX - 10.f, row2Y });
        m_mainLayer->addChild(clicksLabel);

        m_clicksInput = TextInput::create(60.f, "1");
        m_clicksInput->setCommonFilter(CommonFilter::Uint);
        m_clicksInput->setMaxCharCount(2);
        int savedClicks = Mod::get()->getSettingValue<int64_t>("clicks-per-frame");
        m_clicksInput->setString(std::to_string(savedClicks));
        m_clicksInput->setPosition({ leftX + 165.f, row2Y });
        m_clicksInput->setCallback([](const std::string& text) {
            if (text.empty()) return;
            int val = std::clamp(std::stoi(text), 1, 20);
            Mod::get()->setSettingValue<int64_t>("clicks-per-frame", val);
        });
        m_mainLayer->addChild(m_clicksInput);

        // 3. Interruptor: Swift click para Green Orbs
        float row3Y = row2Y - 40.f;
        m_greenToggle = CCMenuItemToggler::createWithStandardSprites(
            this, menu_selector(SwiftClickPopup::onToggleGreen), 0.7f
        );
        m_greenToggle->toggle(Mod::get()->getSettingValue<bool>("green-orbs"));
        m_greenToggle->setPosition({ leftX, row3Y });
        m_buttonMenu->addChild(m_greenToggle);

        auto greenLabel = CCLabelBMFont::create("Swift click para Green Orbs", "bigFont.fnt");
        greenLabel->setScale(0.42f);
        greenLabel->setColor({ 80, 255, 80 });
        greenLabel->setAnchorPoint({ 0.f, 0.5f });
        greenLabel->setPosition({ leftX + 20.f, row3Y });
        m_mainLayer->addChild(greenLabel);

        // 4. Interruptor: Swift click para Black Orbs
        float row4Y = row3Y - 34.f;
        m_blackToggle = CCMenuItemToggler::createWithStandardSprites(
            this, menu_selector(SwiftClickPopup::onToggleBlack), 0.7f
        );
        m_blackToggle->toggle(Mod::get()->getSettingValue<bool>("black-orbs"));
        m_blackToggle->setPosition({ leftX, row4Y });
        m_buttonMenu->addChild(m_blackToggle);

        auto blackLabel = CCLabelBMFont::create("Swift click para Black Orbs", "bigFont.fnt");
        blackLabel->setScale(0.42f);
        blackLabel->setColor({ 180, 180, 180 });
        blackLabel->setAnchorPoint({ 0.f, 0.5f });
        blackLabel->setPosition({ leftX + 20.f, row4Y });
        m_mainLayer->addChild(blackLabel);

        // 5. Interruptor: Swift click para Purple Orbs
        float row5Y = row4Y - 34.f;
        m_purpleToggle = CCMenuItemToggler::createWithStandardSprites(
            this, menu_selector(SwiftClickPopup::onTogglePurple), 0.7f
        );
        m_purpleToggle->toggle(Mod::get()->getSettingValue<bool>("purple-orbs"));
        m_purpleToggle->setPosition({ leftX, row5Y });
        m_buttonMenu->addChild(m_purpleToggle);

        auto purpleLabel = CCLabelBMFont::create("Swift click para Purple Orbs", "bigFont.fnt");
        purpleLabel->setScale(0.42f);
        purpleLabel->setColor({ 230, 100, 255 });
        purpleLabel->setAnchorPoint({ 0.f, 0.5f });
        purpleLabel->setPosition({ leftX + 20.f, row5Y });
        m_mainLayer->addChild(purpleLabel);

        return true;
    }

    void onToggleMain(CCObject*) {
        bool next = !Mod::get()->getSettingValue<bool>("enabled");
        Mod::get()->setSettingValue("enabled", next);
    }

    void onToggleGreen(CCObject*) {
        bool next = !Mod::get()->getSettingValue<bool>("green-orbs");
        Mod::get()->setSettingValue("green-orbs", next);
    }

    void onToggleBlack(CCObject*) {
        bool next = !Mod::get()->getSettingValue<bool>("black-orbs");
        Mod::get()->setSettingValue("black-orbs", next);
    }

    void onTogglePurple(CCObject*) {
        bool next = !Mod::get()->getSettingValue<bool>("purple-orbs");
        Mod::get()->setSettingValue("purple-orbs", next);
    }

public:
    static SwiftClickPopup* create() {
        auto ret = new SwiftClickPopup();
        if (ret && ret->initAnchored(310.f, 240.f)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

// Bola flotante persistente que abre el menú al tocarla
class FloatingBallMenu : public CCMenu {
protected:
    CCSprite* m_ballSprite = nullptr;

public:
    static FloatingBallMenu* create() {
        auto ret = new FloatingBallMenu();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    bool init() override {
        if (!CCMenu::init()) return false;

        this->setID("swift-click-floating-menu"_spr);
        this->setZOrder(99999);

        m_ballSprite = CCSprite::createWithSpriteFrameName("d_circle_01_001.png");
        if (!m_ballSprite) {
            m_ballSprite = CCSprite::create("GJ_button_01.png");
        }
        m_ballSprite->setScale(0.75f);
        m_ballSprite->setColor({ 80, 220, 255 });
        m_ballSprite->setOpacity(190);

        auto label = CCLabelBMFont::create("SC", "bigFont.fnt");
        label->setScale(0.45f);
        label->setPosition(m_ballSprite->getContentSize() / 2);
        m_ballSprite->addChild(label);

        auto btn = CCMenuItemSpriteExtra::create(
            m_ballSprite,
            this,
            menu_selector(FloatingBallMenu::onOpenMenu)
        );

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        this->setPosition({ 35.f, winSize.height - 60.f });
        btn->setPosition({ 0.f, 0.f });

        this->addChild(btn);
        this->setTouchPriority(-500);

        return true;
    }

    void onOpenMenu(CCObject*) {
        if (auto popup = SwiftClickPopup::create()) {
            popup->show();
        }
    }
};

// Mantiene la bola visible en todas las pantallas
class $modify(PersistentBallDirector, CCDirector) {
    void willSwitchToScene(CCScene* scene) {
        CCDirector::willSwitchToScene(scene);
        if (!scene) return;

        if (!scene->getChildByID("swift-click-floating-menu"_spr)) {
            if (auto ballMenu = FloatingBallMenu::create()) {
                scene->addChild(ballMenu);
            }
        }
    }
};

// Lógica principal de múltiples clics por frame
class $modify(SwiftClickLayer, GJBaseGameLayer) {
    struct Fields {
        bool isSwiftClicking = false;
    };

    void performSwiftBurst(int button, bool isPlayer1) {
        if (m_fields->isSwiftClicking) return;
        m_fields->isSwiftClicking = true;

        int count = Mod::get()->getSettingValue<int64_t>("clicks-per-frame");
        count = std::clamp(count, 1, 20);

        GJBaseGameLayer::handleButton(false, button, isPlayer1);
        for (int i = 1; i < count; ++i) {
            GJBaseGameLayer::handleButton(true, button, isPlayer1);
            GJBaseGameLayer::handleButton(false, button, isPlayer1);
        }

        m_fields->isSwiftClicking = false;
    }

    void handleButton(bool down, int button, bool isPlayer1) {
        GJBaseGameLayer::handleButton(down, button, isPlayer1);

        bool mainEnabled = Mod::get()->getSettingValue<bool>("enabled");
        if (mainEnabled && down && button == 1 && !m_fields->isSwiftClicking) {
            this->performSwiftBurst(button, isPlayer1);
        }
    }
};

// Lógica específica al activar Green, Black y Purple Orbs
class $modify(SwiftOrbPlayer, PlayerObject) {
    void ringJump(RingObject* ring, bool p1) {
        PlayerObject::ringJump(ring, p1);
        if (!ring) return;

        int id = ring->m_objectID;
        bool triggerOrbSwift = false;

        if (id == GREEN_ORB_ID && Mod::get()->getSettingValue<bool>("green-orbs")) {
            triggerOrbSwift = true;
        } else if (id == BLACK_ORB_ID && Mod::get()->getSettingValue<bool>("black-orbs")) {
            triggerOrbSwift = true;
        } else if (id == PURPLE_ORB_ID && Mod::get()->getSettingValue<bool>("purple-orbs")) {
            triggerOrbSwift = true;
        }

        if (triggerOrbSwift) {
            if (auto gameLayer = static_cast<SwiftClickLayer*>(GJBaseGameLayer::get())) {
                gameLayer->performSwiftBurst(1, !m_isSecondPlayer);
            }
        }
    }
};
