#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/loader/SettingV3.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include <algorithm>

using namespace geode::prelude;

class $modify(ZoomEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editor) {
        if (!EditorUI::init(editor)) return false;

        // "Zoom" button that opens the keybind settings
        auto sprite = ButtonSprite::create("Zoom");
        sprite->setScale(.5f);
        auto button = CCMenuItemSpriteExtra::create(
            sprite, this, menu_selector(ZoomEditorUI::onZoomSettings)
        );
        auto menu = CCMenu::create();
        auto size = CCDirector::get()->getWinSize();
        menu->setPosition({ 40.f, size.height - 65.f });
        menu->setID("zoom-menu"_spr);
        menu->addChild(button);
        this->addChild(menu, 100);

        this->addEventListener(
            KeybindSettingPressedEventV3(Mod::get(), "zoom-in"),
            [this](Keybind const&, bool down, bool, double) {
                if (down) this->changeZoom(1.f);
            }
        );
        this->addEventListener(
            KeybindSettingPressedEventV3(Mod::get(), "zoom-out"),
            [this](Keybind const&, bool down, bool, double) {
                if (down) this->changeZoom(-1.f);
            }
        );

        return true;
    }

    void changeZoom(float direction) {
        float step = static_cast<float>(
            Mod::get()->getSettingValue<double>("zoom-step")
        );
        float zoom = m_editorLayer->m_objectLayer->getScale();
        this->updateZoom(std::clamp(zoom + step * direction, 0.1f, 4.f));
    }

    void onZoomSettings(CCObject*) {
        openSettingsPopup(Mod::get());
    }
};
