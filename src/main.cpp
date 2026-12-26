#include <Geode/Geode.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include <string>

using namespace geode::prelude;

// look through everything on screen and swap your username in text labels
static void renameIn(CCNode* node, std::string const& real, std::string const& fake) {
    if (!node || typeinfo_cast<CCTextInputNode*>(node)) return; // leave text boxes alone

    if (auto label = typeinfo_cast<CCLabelBMFont*>(node)) {
        std::string text = label->getString();
        if (text == real) label->setString(fake.c_str());
        else if (text == "By " + real) label->setString(("By " + fake).c_str());
        else if (text == "by " + real) label->setString(("by " + fake).c_str());
    }

    for (auto child : CCArrayExt<CCNode*>(node->getChildren())) {
        renameIn(child, real, fake);
    }
}

class $modify(CCScheduler) {
    void update(float dt) {
        CCScheduler::update(dt);

        static float timer = 0.f;
        timer += dt;
        if (timer < 0.1f) return;
        timer = 0.f;

        if (!Mod::get()->getSettingValue<bool>("enabled")) return;
        std::string real = GameManager::get()->m_playerName;
        std::string fake = Mod::get()->getSettingValue<std::string>("username");
        if (real.empty() || fake.empty() || real == fake) return;

        renameIn(CCDirector::get()->getRunningScene(), real, fake);
    }
};
