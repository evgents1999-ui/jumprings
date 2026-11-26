#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <cmath>

using namespace geode::prelude;

// Цвет кольца: берём цвет игрока и подмешиваем белый, чтобы эффект был ярким.
static ccColor4F ringColor(cocos2d::ccColor3B const& c, GLubyte alpha) {
    return {
        (c.r / 255.f) * 0.5f + 0.5f,
        (c.g / 255.f) * 0.5f + 0.5f,
        (c.b / 255.f) * 0.5f + 0.5f,
        alpha / 255.f
    };
}

class $modify(JumpRingsPlayer, PlayerObject) {
    void spawnRing(float radius, float thickness, float endScale, float duration,
                   float delay, ccColor4F color) {
        auto parent = this->getParent();
        if (!parent) return;

        auto ring = CCDrawNode::create();
        if (!ring) return;

        constexpr int segments = 36;
        for (int i = 0; i < segments; ++i) {
            float a1 = static_cast<float>(i) / segments * 2.f * static_cast<float>(M_PI);
            float a2 = static_cast<float>(i + 1) / segments * 2.f * static_cast<float>(M_PI);
            ring->drawSegment(
                ccp(std::cos(a1) * radius, std::sin(a1) * radius),
                ccp(std::cos(a2) * radius, std::sin(a2) * radius),
                thickness,
                color
            );
        }

        ring->setPosition(this->getPosition());
        ring->setBlendFunc({GL_SRC_ALPHA, GL_ONE});
        parent->addChild(ring, 1000);

        auto grow = CCEaseOut::create(CCScaleTo::create(duration, endScale), 2.4f);
        auto fade = CCFadeTo::create(duration, 0);

        ring->runAction(CCSequence::create(
            CCDelayTime::create(delay),
            CCSpawn::create(grow, fade, nullptr),
            CCRemoveSelf::create(true),
            nullptr
        ));
    }

    bool pushButton(PlayerButton button) {
        bool jumped = PlayerObject::pushButton(button);

        if (button == PlayerButton::Jump && jumped) {
            this->spawnRing(16.f, 2.6f, 2.6f, 0.40f, 0.00f, ringColor(this->m_playerColor1, 235));
            this->spawnRing(10.f, 1.9f, 2.0f, 0.32f, 0.06f, ringColor(this->m_playerColor2, 200));
        }

        return jumped;
    }
};
