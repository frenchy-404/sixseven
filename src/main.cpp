#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/binding/FMODAudioEngine.hpp>

using namespace geode::prelude;

class $modify(PlayLayer) {
    inline static int s_sessionAttempt = 0;

    bool init(GJGameLevel * level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects))
            return false;

        // Start at 0 so the first reset makes it 1
        s_sessionAttempt = 0;
        return true;
    }

    void resetLevel() {
        PlayLayer::resetLevel();

        // Increment FIRST so the number matches what the game shows
        s_sessionAttempt++;

        if (s_sessionAttempt != 66) return;

        // --- SOUND ---
        auto soundPath = (Mod::get()->getResourcesDir() / "boom.ogg").string();
        FMODAudioEngine::sharedEngine()->playEffectAsync(soundPath);

        // --- FULLSCREEN IMAGE ---
        auto imagePath = (Mod::get()->getResourcesDir() / "sixseven.png").string();
        auto sprite = CCSprite::create(imagePath.c_str());
        if (!sprite) return;

        auto win = CCDirector::sharedDirector()->getWinSize();

        // Center it
        sprite->setPosition({ win.width / 2.f, win.height / 2.f });

        // Scale to fill the entire screen (may crop slightly depending on aspect ratio)
        auto size = sprite->getContentSize();
        float scaleX = win.width / size.width;
        float scaleY = win.height / size.height;
        float scale = std::max(scaleX, scaleY); // fill screen
        sprite->setScale(scale);

        sprite->setOpacity(255);
        this->addChild(sprite, 9999);

        // Fade out over 0.5s, then remove
        auto fade = CCFadeOut::create(0.5f);
        auto remove = CCCallFuncN::create(
            sprite,
            callfuncN_selector(CCNode::removeFromParentAndCleanup)
        );
        sprite->runAction(CCSequence::create(fade, remove, nullptr));
    }
};
