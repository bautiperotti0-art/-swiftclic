#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;

class $modify(SwiftClickLayer, GJBaseGameLayer) {
    struct Fields {
        bool isSwiftClicking = false;
    };

    void handleButton(bool down, int button, bool isPlayer1) {
        GJBaseGameLayer::handleButton(down, button, isPlayer1);

        // Si presionaste el botón de salto (button == 1) y no estamos ya dentro del ciclo
        if (down && button == 1 && !m_fields->isSwiftClicking) {
            m_fields->isSwiftClicking = true;
            // Fuerza la liberación del clic en el mismo frame
            GJBaseGameLayer::handleButton(false, button, isPlayer1);
            m_fields->isSwiftClicking = false;
        }
    }
};
