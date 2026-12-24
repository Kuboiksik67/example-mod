#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/ScrollLayer.hpp>
#include <Geode/ui/TextInput.hpp>

#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

using namespace geode::prelude;

struct MashupEntry {
    int songId;
    std::string title;
    std::string author;
    std::string url;
};

// ==========================================
// TUTAJ DODAJEZ NOWE MASHUPY (kopiuj blok { ... })
// ==========================================
static std::vector<MashupEntry> getMashups() {
    return {
        {
            0, // wpisz ID piosenki z GD (np. 123456)
            "example1 x example2",
            "example3",
            "https://discord.com"
        },
    };
}

static std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return s;
}

class MashupsPopup : public geode::Popup<> {
protected:
    int m_filterSongId = -1; // -1 = wszystkie mashupy, >= 0 = tylko podane songId
    std::string m_query;

    ScrollLayer* m_scroll = nullptr;
    TextInput* m_searchInput = nullptr;

    bool initPopup(int filterSongId) {
        m_filterSongId = filterSongId;
        if (!this->initAnchored(420.f, 270.f)) {
            return false;
        }
        return true;
    }

    void setup() override {
        if (m_filterSongId >= 0) {
            this->setTitle(fmt::format("Mashupy (ID: {})", m_filterSongId).c_str());
        } else {
            this->setTitle("Mashupy z Discorda");
        }

        auto size = m_mainLayer->getContentSize();

        // Wyszukiwarka (styl zbliżony do okienka wyboru piosenki)
        float listTopY = size.height - 46.f;
        if (m_filterSongId < 0) {
            m_searchInput = TextInput::create(size.width - 40.f, "Szukaj (np. Killbot x Luty)...");
            m_searchInput->setPosition({size.width / 2.f, size.height - 56.f});
            m_searchInput->setCallback([this](std::string const& text) {
                m_query = text;
                this->rebuildList();
            });
            m_mainLayer->addChild(m_searchInput);
            listTopY = size.height - 82.f;
        }

        // Tło listy jak w okienkach GD/edytora
        float listHeight = listTopY - 18.f;
        auto bg = CCScale9Sprite::create("square02b_001.png");
        bg->setContentSize({size.width - 36.f, listHeight});
        bg->setColor({0, 0, 0});
        bg->setOpacity(95);
        bg->setPosition({size.width / 2.f, 18.f + listHeight / 2.f});
        m_mainLayer->addChild(bg);

        m_scroll = ScrollLayer::create({size.width - 44.f, listHeight - 8.f});
        m_scroll->setPosition({22.f, 22.f});
        m_mainLayer->addChild(m_scroll);

        this->rebuildList();
    }

    void rebuildList() {
        auto content = m_scroll->m_contentLayer;
        content->removeAllChildren();

        std::string q = toLower(m_query);
        std::vector<MashupEntry> filtered;

        for (auto const& item : getMashups()) {
            if (m_filterSongId >= 0 && item.songId != m_filterSongId) {
                continue;
            }
            if (!q.empty()) {
                std::string hayTitle = toLower(item.title);
                std::string hayAuthor = toLower(item.author);
                if (hayTitle.find(q) == std::string::npos && hayAuthor.find(q) == std::string::npos) {
                    continue;
                }
            }
            filtered.push_back(item);
        }

        float rowH = 42.f;
        float w = m_scroll->getContentSize().width;
        float totalH = std::max(m_scroll->getContentSize().height, filtered.size() * rowH);
        content->setContentSize({w, totalH});

        if (filtered.empty()) {
            auto emptyLbl = CCLabelBMFont::create("Brak mashupow", "bigFont.fnt");
            emptyLbl->setScale(0.45f);
            emptyLbl->setPosition({w / 2.f, totalH / 2.f});
            content->addChild(emptyLbl);
            m_scroll->moveToTop();
            return;
        }

        float y = totalH - rowH / 2.f;
        for (auto const& item : filtered) {
            auto row = CCNode::create();
            row->setContentSize({w, rowH});
            row->setPosition({w / 2.f, y});

            auto titleLbl = CCLabelBMFont::create(item.title.c_str(), "bigFont.fnt");
            titleLbl->setScale(0.42f);
            titleLbl->setAnchorPoint({0.f, 0.5f});
            titleLbl->setPosition({10.f, rowH * 0.65f});
            row->addChild(titleLbl);

            auto subLbl = CCLabelBMFont::create(
                fmt::format("By: {}  |  ID: {}", item.author, item.songId).c_str(),
                "goldFont.fnt"
            );
            subLbl->setScale(0.38f);
            subLbl->setAnchorPoint({0.f, 0.5f});
            subLbl->setPosition({10.f, rowH * 0.28f});
            row->addChild(subLbl);

            if (!item.url.empty()) {
                auto menu = CCMenu::create();
                menu->setPosition({0.f, 0.f});

                auto spr = ButtonSprite::create("DC", 34, true, "bigFont.fnt", "GJ_button_01.png", 26.f, 0.5f);
                auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(MashupsPopup::onOpenUrl));
                btn->setUserObject(CCString::create(item.url));
                btn->setPosition({w - 30.f, rowH / 2.f});
                menu->addChild(btn);
                row->addChild(menu);
            }

            content->addChild(row);
            y -= rowH;
        }

        m_scroll->moveToTop();
    }

    void onOpenUrl(CCObject* sender) {
        auto btn = static_cast<CCMenuItemSpriteExtra*>(sender);
        if (auto str = static_cast<CCString*>(btn->getUserObject())) {
            web::openLinkInBrowser(str->getCString());
        }
    }

public:
    static MashupsPopup* create(int filterSongId = -1) {
        auto ret = new MashupsPopup();
        if (ret->initPopup(filterSongId)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

// 1. Przycisk w głównym menu (wszystkie mashupy + wyszukiwarka)
class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto spr = CCSprite::createWithSpriteFrameName("GJ_musicIcon_001.png");
        auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(MyMenuLayer::onOpenMashups));

        if (auto menu = this->getChildByID("bottom-menu")) {
            menu->addChild(btn);
            menu->updateLayout();
        }

        return true;
    }

    void onOpenMashups(CCObject*) {
        MashupsPopup::create(-1)->show();
    }
};

// 2. Przycisk w poziomie po prawej stronie boxa piosenki (filtr po songId)
class $modify(MyLevelInfoLayer, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) {
            return false;
        }

        int songId = level ? level->m_songID : 0;

        auto discSpr = CCSprite::createWithSpriteFrameName("GJ_musicIcon_001.png");
        if (!discSpr) {
            discSpr = CCSprite::create("GJ_button_01.png");
        }
        discSpr->setScale(0.75f);

        auto btn = CCMenuItemSpriteExtra::create(
            discSpr,
            this,
            menu_selector(MyLevelInfoLayer::onOpenLevelMashups)
        );
        btn->setTag(songId);

        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});

        if (m_songWidget) {
            auto boxPos = m_songWidget->getPosition();
            auto boxSize = m_songWidget->getContentSize();
            // Prawa strona boxa piosenki (obok kosza)[cite: 2]
            btn->setPosition({
                boxPos.x + boxSize.width * 0.5f + 18.f,
                boxPos.y - boxSize.height * 0.25f
            });
        } else {
            btn->setPosition({this->getContentSize().width - 45.f, 95.f});
        }

        menu->addChild(btn);
        this->addChild(menu, 20);

        return true;
    }

    void onOpenLevelMashups(CCObject* sender) {
        auto btn = static_cast<CCNode*>(sender);
        int songId = btn ? btn->getTag() : -1;
        MashupsPopup::create(songId)->show();
    }
};
