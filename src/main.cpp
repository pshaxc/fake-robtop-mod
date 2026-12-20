#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/ProfilePage.hpp>
#include <Geode/modify/RateStarsLayer.hpp>

using namespace geode::prelude;

// Adds a "Fake Rate" star button to every level page
class $modify(FakeRateLevelLayer, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;

        auto rateSpr = CCSprite::createWithSpriteFrameName("GJ_starBtn_001.png");
        auto rateBtn = CCMenuItemSpriteExtra::create(
            rateSpr, this, menu_selector(FakeRateLevelLayer::onFakeRate)
        );
        rateBtn->setID("fake-rate-btn"_spr);

        if (auto leftMenu = this->getChildByID("left-side-menu")) {
            leftMenu->addChild(rateBtn);
            leftMenu->updateLayout();
        }
        return true;
    }

    void onFakeRate(CCObject*) {
        auto popup = RateStarsLayer::create(m_level->m_levelID.value(), false, true);
        popup->show();
    }
};

// Makes the Rate popup show a fake confirmation instead of failing
class $modify(ClientRateStarsLayer, RateStarsLayer) {
    void onRate(CCObject* sender) {
        FLAlertLayer::create(
            "RobTop Admin (Client)",
            fmt::format("Locally rated level with {} stars!", m_starsRate),
            "OK"
        )->show();
        this->keyBackClicked();
    }
};

// Adds "Grant Mod" and "Ban User" buttons to player profiles
class $modify(FakeAdminProfilePage, ProfilePage) {
    void loadPageFromUserInfo(GJUserScore* score) {
        ProfilePage::loadPageFromUserInfo(score);

        if (this->getChildByIDRecursive("fake-mod-btn"_spr)) return;

        auto modSpr = CCSprite::createWithSpriteFrameName("modBadge_01_01.png");
        auto modBtn = CCMenuItemSpriteExtra::create(
            modSpr, this, menu_selector(FakeAdminProfilePage::onGrantFakeMod)
        );
        modBtn->setID("fake-mod-btn"_spr);

        auto banSpr = CCSprite::createWithSpriteFrameName("GJ_deleteBtn_001.png");
        banSpr->setScale(0.8f);
        auto banBtn = CCMenuItemSpriteExtra::create(
            banSpr, this, menu_selector(FakeAdminProfilePage::onFakeBan)
        );
        banBtn->setID("fake-ban-btn"_spr);

        if (auto leftMenu = m_mainLayer->getChildByID("left-menu")) {
            leftMenu->addChild(modBtn);
            leftMenu->addChild(banBtn);
            leftMenu->updateLayout();
        }
    }

    void onGrantFakeMod(CCObject*) {
        int accID = m_score->m_accountID;
        bool isMod = Mod::get()->getSavedValue<bool>(fmt::format("mod_{}", accID), false);
        Mod::get()->setSavedValue(fmt::format("mod_{}", accID), !isMod);

        FLAlertLayer::create(
            "Mod Status Updated",
            fmt::format("{} now has Client-Side Moderator: {}", m_score->m_userName, !isMod ? "ON" : "OFF"),
            "OK"
        )->show();
    }

    void onFakeBan(CCObject*) {
        int accID = m_score->m_accountID;
        Mod::get()->setSavedValue(fmt::format("banned_{}", accID), true);

        FLAlertLayer::create(
            "User Banned (Client)",
            fmt::format("{} has been banned on your client!", m_score->m_userName),
            "OK"
        )->show();
    }
};
