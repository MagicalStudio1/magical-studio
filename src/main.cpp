#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <functional>
#include "Localization.hpp"
#include "Deco.hpp"

using namespace geode::prelude;
using namespace magical;

static std::vector<std::string> styleIds() {
    std::vector<std::string> v;
    for (auto const& s : deco::kStyles) v.push_back(s.id);
    return v;
}
static const std::vector<std::string> kPatterns = {"auto", "clean", "focal", "corners", "stripes", "grid"};
static const std::vector<std::string> kBgs = {"style", "grid", "layered", "minimal", "patterned", "none"};

// Chuyen sang gia tri ke tiep trong danh sach va luu vao setting.
static void cycleSetting(std::string const& key, std::vector<std::string> const& opts) {
    auto cur = Mod::get()->getSettingValue<std::string>(key);
    auto it = std::find(opts.begin(), opts.end(), cur);
    size_t i = (it == opts.end()) ? 0 : (size_t)(it - opts.begin() + 1) % opts.size();
    Mod::get()->setSettingValue<std::string>(key, opts[i]);
}

static void toggleSetting(std::string const& key) {
    Mod::get()->setSettingValue<bool>(key, !Mod::get()->getSettingValue<bool>(key));
}

static std::string onOff(bool b) { return loc::tr(b ? "ui.on" : "ui.off"); }

class StudioPopup : public FLAlertLayer {
protected:
    struct Row { ButtonSprite* spr; std::function<std::string()> text; };
    std::vector<Row> m_rows;
    CCNode* m_root = nullptr;
    CCLabelBMFont* m_title = nullptr;

    bool init() {
        if (!FLAlertLayer::init(150)) return false;
        m_noElasticity = true;
        this->setTouchEnabled(true);
        this->setKeypadEnabled(true);

        auto win = CCDirector::get()->getWinSize();
        m_mainLayer = CCLayer::create();
        this->addChild(m_mainLayer);

        m_root = CCNode::create();
        m_root->setPosition(win / 2);
        m_root->setScale(0.85f);
        m_mainLayer->addChild(m_root);

        auto bg = CCScale9Sprite::create("GJ_square01.png");
        bg->setContentSize({320.f, 340.f});
        m_root->addChild(bg, -1);

        m_title = CCLabelBMFont::create(loc::tr("ui.title").c_str(), "goldFont.fnt");
        m_title->setScale(0.9f);
        m_title->setPosition({0.f, 148.f});
        m_root->addChild(m_title);

        m_buttonMenu = CCMenu::create();
        m_buttonMenu->setPosition({0.f, 0.f});
        m_root->addChild(m_buttonMenu);

        build();
        handleTouchPriority(this);
        return true;
    }

    void addRow(float x, float y, float w, std::function<std::string()> text, std::function<void()> onClick) {
        auto spr = ButtonSprite::create(text().c_str(), (int)w, true, "goldFont.fnt", "GJ_button_04.png", 30.f, 0.6f);
        auto btn = CCMenuItemExt::createSpriteExtra(spr, [this, onClick](CCMenuItemSpriteExtra*) {
            onClick();
            this->refresh();
        });
        btn->setPosition({x, y});
        m_buttonMenu->addChild(btn);
        m_rows.push_back({spr, text});
    }

    void build() {
        auto S = [](std::string const& k) { return Mod::get()->getSettingValue<std::string>(k); };

        addRow(0, 105, 290, [] { return loc::tr("ui.language") + ": " + loc::langName(loc::current()); },
            [] { cycleSetting("language", loc::kLangs); });
        addRow(0, 71, 290, [S] { return loc::tr("ui.style") + ": " + S("style"); },
            [] { cycleSetting("style", styleIds()); });
        addRow(0, 37, 290, [S] { return loc::tr("ui.pattern") + ": " + loc::tr("pattern." + S("pattern")); },
            [] { cycleSetting("pattern", kPatterns); });
        addRow(0, 3, 290, [S] { return loc::tr("ui.bg") + ": " + loc::tr("bg." + S("bg-style")); },
            [] { cycleSetting("bg-style", kBgs); });
        addRow(0, -31, 290, [] { return loc::tr("ui.3d") + ": " + onOff(Mod::get()->getSettingValue<bool>("enable-3d")); },
            [] { toggleSetting("enable-3d"); });
        addRow(0, -65, 290, [] { return loc::tr("ui.color") + ": " + onOff(Mod::get()->getSettingValue<bool>("use-custom-color")); },
            [] { toggleSetting("use-custom-color"); });

        addRow(-73, -105, 140, [] { return loc::tr("ui.decorate"); }, [this] { onDecorate(); });
        addRow(73, -105, 140, [] { return loc::tr("ui.remove"); }, [this] { onRemove(); });
        addRow(0, -142, 140, [] { return loc::tr("ui.close"); }, [this] { this->keyBackClicked(); });
    }

    void refresh() {
        for (auto& r : m_rows) r.spr->setString(r.text().c_str());
        m_title->setString(loc::tr("ui.title").c_str());
    }

    void onDecorate() {
        auto ui = EditorUI::get();
        if (!ui) return;
        auto sel = ui->getSelectedObjects();
        if (!sel || sel->count() == 0) {
            Notification::create(loc::tr("msg.noselect"), NotificationIcon::Error)->show();
            return;
        }
        auto m = Mod::get();
        deco::Params P;
        P.style = m->getSettingValue<std::string>("style");
        P.pattern = m->getSettingValue<std::string>("pattern");
        P.bg = m->getSettingValue<std::string>("bg-style");
        P.use3d = m->getSettingValue<bool>("enable-3d");
        P.custom = m->getSettingValue<bool>("use-custom-color");
        P.customColor = m->getSettingValue<ccColor3B>("custom-color");
        P.maxObjects = (int)m->getSettingValue<int64_t>("max-objects");

        bool hit = false;
        int n = deco::apply(ui->m_editorLayer, sel, P, hit);
        if (hit) Notification::create(loc::trf("msg.limit", P.maxObjects), NotificationIcon::Warning)->show();
        else Notification::create(loc::trf("msg.done", n), NotificationIcon::Success)->show();
    }

    void onRemove() {
        auto ui = EditorUI::get();
        int n = ui ? deco::removeLast(ui->m_editorLayer) : 0;
        if (n == 0) Notification::create(loc::tr("msg.nothing"), NotificationIcon::Warning)->show();
        else Notification::create(loc::trf("msg.removed", n), NotificationIcon::Success)->show();
    }

    void keyBackClicked() override {
        this->setKeypadEnabled(false);
        this->setTouchEnabled(false);
        this->removeFromParentAndCleanup(true);
    }

public:
    static StudioPopup* create() {
        auto ret = new StudioPopup();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }
};

class $modify(MagicalEditorUI, EditorUI) {
    bool init(LevelEditorLayer* lel) {
        if (!EditorUI::init(lel)) return false;
        if (!Mod::get()->getSettingValue<bool>("enabled")) return true;

        auto spr = ButtonSprite::create(loc::tr("ui.button").c_str(), 40, true, "goldFont.fnt", "GJ_button_04.png", 26.f, 0.6f);
        auto btn = CCMenuItemExt::createSpriteExtra(spr, [](CCMenuItemSpriteExtra*) {
            if (auto p = StudioPopup::create()) p->show();
        });
        btn->setID("deco-button"_spr);

        if (auto menu = this->getChildByID("undo-menu")) {
            menu->addChild(btn);
            menu->updateLayout();
        } else {
            auto m = CCMenu::create();
            m->setPosition({50.f, CCDirector::get()->getWinSize().height - 40.f});
            m->addChild(btn);
            this->addChild(m);
        }
        return true;
    }
};
