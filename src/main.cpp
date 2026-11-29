#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/CCDirector.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>

using namespace geode::prelude;

constexpr int GREEN_ORB_ID = 1022;
constexpr int BLACK_ORB_ID = 1333;
constexpr int PURPLE_ORB_ID = 141;

static CCPoint g_ballPos = { -1.f, -1.f };

class SwiftClickPopup : public geode::Popup {
protected:
    bool init() override {
        if (!Popup::init(310.f, 240.f)) return false;
        this->setTitle("Swift Click Menu");

        auto winSize = m_mainLayer->getContentSize();
        float y = winSize.height - 60.f;
        float x = 35.f;

        auto addToggle = [&](const char* text, const char* key, ccColor3B color, float scale, bool jumpOnEnable = false) {
            auto toggler = CCMenuItemToggler::createWithStandardSprites(
                this, menu_selector(SwiftClickPopup::onToggleSetting), scale
            );
            toggler->setID(key);
            toggler->setTag(jumpOnEnable ? 1 : 0);
            toggler->toggle(Mod::get()->getSettingValue<bool>(key));
            toggler->setPosition({ x, y });
            m_buttonMenu->addChild(toggler);

            auto lbl = CCLabelBMFont::create(text, "bigFont.fnt");
            lbl->setScale(scale * 0.65f);
            lbl->setColor(color);
            lbl->setAnchorPoint({ 0.f, 0.5f });
            lbl->setPosition({ x + 22.f, y });
            m_mainLayer->addChild(lbl);
            y -= 36.f;
        };

        addToggle("Swift Click", "enabled", { 255, 255, 255 }, 0.78f, true);

        auto clicksLbl = CCLabelBMFont::create("Clics por frame:", "goldFont.fnt");
        clicksLbl->setScale(0.55f);
        clicksLbl->setAnchorPoint({ 0.f, 0.5f });
        clicksLbl->setPosition({ x - 10.f, y });
        m_mainLayer->addChild(clicksLbl);

        auto input = TextInput::create(75.f, "1");
        input->setCommonFilter(CommonFilter::Uint);
        input->setMaxCharCount(4);
        input->setString(std::to_string(Mod::get()->getSettingValue<int64_t>("clicks-per-frame")));
        input->setPosition({ x + 170.f, y });
        input->setCallback([](const std::string& text) {
            if (text.empty()) return;
            int val = std::clamp(std::stoi(text), 1, 1000);
            Mod::get()->setSettingValue<int64_t>("clicks-per-frame", val);
        });
        m_mainLayer->addChild(input);
        y -= 38.f;

        addToggle("Swift click para Green Orbs", "green-orbs", { 80, 255, 80 }, 0.68f);
        addToggle("Swift click para Black Orbs", "black-orbs", { 180, 180, 180 }, 0.68f);
        addToggle("Swift click para Purple Orbs", "purple-orbs", { 230, 100, 255 }, 0.68f);

        return true;
    }

    void onToggleSetting(CCObject* sender) {
        auto item = static_cast<CCMenuItemToggler*>(sender);
        std::string key = item->getID();
        bool next = !Mod::get()->getSettingValue<bool>(key);
        Mod::get()->setSettingValue(key, next);

        if (next && item->getTag() == 1) {
            if (auto gl = GJBaseGameLayer::get()) {
                gl->handleButton(true, 1, true);
                gl->handleButton(false, 1, true);
            }
        }
    }

public:
    static SwiftClickPopup* create() {
        auto ret = new SwiftClickPopup();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

class FloatingBallLayer : public CCLayer {
protected:
    CCSprite* m_ball = nullptr;
    bool m_dragging = false;
    bool m_moved = false;
    CCPoint m_startPos = { 0.f, 0.f };

public:
    static FloatingBallLayer* create() {
        auto ret = new FloatingBallLayer();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    bool init() override {
        if (!CCLayer::init()) return false;
        this->setID("swift-click-floating-menu"_spr);
        this->setZOrder(99999);
        this->setTouchEnabled(true);
        this->setTouchMode(kCCTouchesOneByOne);
        this->setTouchPriority(-500);

        m_ball = CCSprite::createWithSpriteFrameName("d_circle_01_001.png");
        if (!m_ball) m_ball = CCSprite::create("GJ_button_01.png");
        m_ball->setScale(0.8f);
        m_ball->setColor({ 80, 220, 255 });
        m_ball->setOpacity(195);

        auto lbl = CCLabelBMFont::create("SC", "bigFont.fnt");
        lbl->setScale(0.45f);
        lbl->setPosition(m_ball->getContentSize() / 2);
        m_ball->addChild(lbl);

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        if (g_ballPos.x < 0.f) g_ballPos = { 35.f, winSize.height - 60.f };
        m_ball->setPosition(g_ballPos);
        this->addChild(m_ball);
        return true;
    }

    bool ccTouchBegan(CCTouch* t, CCEvent*) override {
        if (!m_ball || !this->isVisible()) return false;
        if (ccpDistance(t->getLocation(), m_ball->getPosition()) <= 28.f) {
            m_dragging = true;
            m_moved = false;
            m_startPos = t->getLocation();
            m_ball->setScale(0.9f);
            return true;
        }
        return false;
    }

    void ccTouchMoved(CCTouch* t, CCEvent*) override {
        if (!m_dragging || !m_ball) return;
        CCPoint p = t->getLocation();
        if (ccpDistance(p, m_startPos) > 6.f) m_moved = true;
        if (m_moved) {
            auto ws = CCDirector::sharedDirector()->getWinSize();
            g_ballPos = { std::clamp(p.x, 20.f, ws.width - 20.f), std::clamp(p.y, 20.f, ws.height - 20.f) };
            m_ball->setPosition(g_ballPos);
        }
    }

    void ccTouchEnded(CCTouch*, CCEvent*) override {
        if (!m_dragging) return;
        m_dragging = false;
        if (m_ball) m_ball->setScale(0.8f);
        if (!m_moved) {
            if (auto popup = SwiftClickPopup::create()) popup->show();
        }
    }

    void ccTouchCancelled(CCTouch*, CCEvent*) override {
        m_dragging = false;
        if (m_ball) m_ball->setScale(0.8f);
    }
};

class $modify(PersistentBallDirector, CCDirector) {
    void willSwitchToScene(CCScene* scene) {
        CCDirector::willSwitchToScene(scene);
        if (!scene || scene->getChildByID("swift-click-floating-menu"_spr)) return;
        if (auto layer = FloatingBallLayer::create()) scene->addChild(layer);
    }
};

class $modify(SwiftClickLayer, GJBaseGameLayer) {
    struct Fields {
        bool isSwiftClicking = false;
    };

    void performSwiftBurst(int button, bool isPlayer1) {
        if (m_fields->isSwiftClicking) return;
        m_fields->isSwiftClicking = true;

        int count = std::clamp<int>(Mod::get()->getSettingValue<int64_t>("clicks-per-frame"), 1, 1000);
        GJBaseGameLayer::handleButton(false, button, isPlayer1);
        for (int i = 1; i < count; ++i) {
            GJBaseGameLayer::handleButton(true, button, isPlayer1);
            GJBaseGameLayer::handleButton(false, button, isPlayer1);
        }

        m_fields->isSwiftClicking = false;
    }

    void handleButton(bool down, int button, bool isPlayer1) {
        GJBaseGameLayer::handleButton(down, button, isPlayer1);
        if (Mod::get()->getSettingValue<bool>("enabled") && down && button == 1 && !m_fields->isSwiftClicking) {
            this->performSwiftBurst(button, isPlayer1);
        }
    }
};

class $modify(SwiftOrbPlayer, PlayerObject) {
    void ringJump(RingObject* ring, bool p1) {
        PlayerObject::ringJump(ring, p1);
        if (!ring) return;

        int id = ring->m_objectID;
        bool trigger = (id == GREEN_ORB_ID && Mod::get()->getSettingValue<bool>("green-orbs")) ||
                       (id == BLACK_ORB_ID && Mod::get()->getSettingValue<bool>("black-orbs")) ||
                       (id == PURPLE_ORB_ID && Mod::get()->getSettingValue<bool>("purple-orbs"));

        if (trigger) {
            if (auto gl = static_cast<SwiftClickLayer*>(GJBaseGameLayer::get())) {
                gl->performSwiftBurst(1, !m_isSecondPlayer);
            }
        }
    }
};
