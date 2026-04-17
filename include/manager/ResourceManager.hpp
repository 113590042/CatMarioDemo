#ifndef RESOURCE_MANAGER_HPP
#define RESOURCE_MANAGER_HPP

#include <memory>
#include <string>
#include <vector>
#include "Core/Drawable.hpp"
#include "Util/SFX.hpp"
#include "Util/BGM.hpp"

class ResourceManager {
public:
    ResourceManager() = default;
    ~ResourceManager() = default;

    void LoadAll();

    std::shared_ptr<Core::Drawable> GetImage(const int id, const int category) {
        return m_Images[id][category];
    }

    std::shared_ptr<Core::Drawable> GetLevelBackground() {
        return m_TitleBackground;
    }

    std::shared_ptr<Core::Drawable> GetTitleBackground() {
        return m_TitleBackground;
    }

    std::shared_ptr<Util::SFX> GetSound(int id) {
        return m_Sounds[id];
    }

    std::shared_ptr<Util::BGM> GetMusic(int id) {
        return m_Musics[id];
    }

    std::shared_ptr<Core::Drawable> SlicedImage(int sheetIndex, int x, int y, int w, int h, bool useColorKey = true) const;

private:
    std::shared_ptr<Core::Drawable> CreatePipeTileImage(bool topSegment) const;

// Follows OpenSyobon's grap[161][8]
    std::shared_ptr<Core::Drawable> m_Images[161][8] = {};
    
    // Follows OpenSyobon's mgrap[51] (Original large sheets, maybe keep for reference)
    std::shared_ptr<SDL_Surface> m_Sheets[51] = {};
    std::string m_SheetPaths[51] = {};

    // Sounds (oto[19]) and Music (otom[6])
    std::shared_ptr<Util::SFX> m_Sounds[19] = {};
    std::shared_ptr<Util::BGM> m_Musics[6] = {};

    std::shared_ptr<Core::Drawable> m_TitleBackground = nullptr;
};

#endif
