#include "manager/ResourceManager.hpp"

#include "core/ResourceIndices.hpp"
#include "core/SurfaceImage.hpp"
#include "Util/Logger.hpp"

namespace {
constexpr Uint8 kColorKeyR = 153;
constexpr Uint8 kColorKeyG = 255;
constexpr Uint8 kColorKeyB = 255;

void FillRect(SDL_Surface* surface, const SDL_Rect& rect, const Uint32 color) {
    SDL_FillRect(surface, &rect, color);
}
}

void ResourceManager::LoadAll() {
    LOG_INFO("Loading Resources...");

    auto loadSheet = [this](const int index, const char* path) {
        SDL_Surface* raw = IMG_Load(path);
        m_Sheets[index] = std::shared_ptr<SDL_Surface>(raw, SDL_FreeSurface);
        m_SheetPaths[index] = path;

        if (!m_Sheets[index]) {
            LOG_ERROR("Failed to load sheet {} : {}", index, path);
            return;
        }

        SDL_SetColorKey(
            m_Sheets[index].get(),
            SDL_TRUE,
            SDL_MapRGB(m_Sheets[index]->format, kColorKeyR, kColorKeyG, kColorKeyB)
        );
    };

    // ------------------------------------------------------------
    // mgrap[] exact order from original loadg.cpp
    // ------------------------------------------------------------
    loadSheet(SHEET_PLAYER,     RESOURCE_DIR "assets/player.PNG");
    loadSheet(SHEET_BLOCK,      RESOURCE_DIR "assets/brock.PNG");
    loadSheet(SHEET_ITEM,       RESOURCE_DIR "assets/item.PNG");
    loadSheet(SHEET_ENEMY,      RESOURCE_DIR "assets/teki.PNG");
    loadSheet(SHEET_BACKGROUND, RESOURCE_DIR "assets/haikei.PNG");
    loadSheet(SHEET_BLOCK2,     RESOURCE_DIR "assets/brock2.PNG");
    loadSheet(SHEET_OMAKE,      RESOURCE_DIR "assets/omake.PNG");
    loadSheet(SHEET_OMAKE2,     RESOURCE_DIR "assets/omake2.PNG");
    loadSheet(SHEET_TITLE,      RESOURCE_DIR "assets/syobon3.PNG");

    // optional project-side custom title background
    if (SDL_Surface* bgRaw = IMG_Load(RESOURCE_DIR "assets/background.png")) {
        auto bgShared = std::shared_ptr<SDL_Surface>(bgRaw, SDL_FreeSurface);
        m_TitleBackground = std::make_shared<SurfaceImage>(bgShared);
    }

    // ------------------------------------------------------------
    // category 0 : player
    // original:
    // grap[40][0], grap[0][0], grap[1][0], grap[2][0], grap[3][0], grap[41][0]
    // ------------------------------------------------------------
    m_Images[ID_PLAYER_STAND][CAT_PLAYER] = SlicedImage(SHEET_PLAYER, 0, 0, 30, 36);
    m_Images[ID_PLAYER_FRAME0][CAT_PLAYER] = SlicedImage(SHEET_PLAYER, 31 * 4, 0, 30, 36);
    m_Images[ID_PLAYER_FRAME1][CAT_PLAYER] = SlicedImage(SHEET_PLAYER, 31 * 1, 0, 30, 36);
    m_Images[ID_PLAYER_FRAME2][CAT_PLAYER] = SlicedImage(SHEET_PLAYER, 31 * 2, 0, 30, 36);
    m_Images[ID_PLAYER_FRAME3][CAT_PLAYER] = SlicedImage(SHEET_PLAYER, 31 * 3, 0, 30, 36);
    m_Images[ID_PLAYER_BIG][CAT_PLAYER]    = SlicedImage(SHEET_OMAKE, 50, 0, 51, 73);

    // original old ResourceManager also stored title into [30][0]
    if (m_Sheets[SHEET_TITLE]) {
        m_Images[ID_TITLE_MAIN][CAT_PLAYER] = SlicedImage(
            SHEET_TITLE,
            0,
            0,
            m_Sheets[SHEET_TITLE]->w,
            m_Sheets[SHEET_TITLE]->h
        );
    }

    // ------------------------------------------------------------
    // category 1 : block
    // original x1 = 1
    // ------------------------------------------------------------
    for (int t = 0; t <= 6; ++t) {
        m_Images[t][CAT_BLOCK]      = SlicedImage(SHEET_BLOCK, 33 * t, 0, 30, 30);
        m_Images[t + 30][CAT_BLOCK] = SlicedImage(SHEET_BLOCK, 33 * t, 33, 30, 30);
        m_Images[t + 60][CAT_BLOCK] = SlicedImage(SHEET_BLOCK, 33 * t, 66, 30, 30);
        m_Images[t + 90][CAT_BLOCK] = SlicedImage(SHEET_BLOCK, 33 * t, 99, 30, 30);
    }

    m_Images[ID_BLOCK_8][CAT_BLOCK]   = SlicedImage(SHEET_BLOCK, 33 * 7, 0, 30, 30);
    m_Images[ID_BLOCK_16][CAT_BLOCK]  = SlicedImage(SHEET_ITEM, 33 * 6, 0, 24, 27);
    m_Images[ID_BLOCK_10][CAT_BLOCK]  = SlicedImage(SHEET_BLOCK, 33 * 9, 0, 30, 30);
    m_Images[ID_BLOCK_40][CAT_BLOCK]  = CreatePipeTileImage(true);
    m_Images[ID_BLOCK_41][CAT_BLOCK]  = CreatePipeTileImage(false);
    m_Images[ID_BLOCK_70][CAT_BLOCK]  = SlicedImage(SHEET_BLOCK, 33 * 9, 66, 30, 30);
    m_Images[ID_BLOCK_100][CAT_BLOCK] = SlicedImage(SHEET_BLOCK, 33 * 9, 99, 30, 30);

    // ------------------------------------------------------------
    // category 5 : misc / block2
    // original x1 = 5
    // ------------------------------------------------------------
    for (int t = 0; t <= 6; ++t) {
        m_Images[t][CAT_MISC] = SlicedImage(SHEET_BLOCK2, 33 * t, 0, 30, 30);
    }

    m_Images[ID_MISC_10][CAT_MISC] = SlicedImage(SHEET_BLOCK2, 33 * 1, 33, 30, 30);
    m_Images[ID_MISC_11][CAT_MISC] = SlicedImage(SHEET_BLOCK2, 33 * 2, 33, 30, 30);
    m_Images[ID_MISC_12][CAT_MISC] = SlicedImage(SHEET_BLOCK2, 33 * 0, 66, 30, 30);
    m_Images[ID_MISC_13][CAT_MISC] = SlicedImage(SHEET_BLOCK2, 33 * 1, 66, 30, 30);
    m_Images[ID_MISC_14][CAT_MISC] = SlicedImage(SHEET_BLOCK2, 33 * 2, 66, 30, 30);

    // background section later overwrites grap[0][5]
    // original:
    // grap[0][5] = DerivationGraph(167, 0, 45, 45, mgrap[6]);
    m_Images[ID_MISC_0][CAT_MISC] = SlicedImage(SHEET_OMAKE, 167, 0, 45, 45);

    // ------------------------------------------------------------
    // category 2 : item
    // original x1 = 2
    // ------------------------------------------------------------
    for (int t = 0; t <= 5; ++t) {
        m_Images[t][CAT_ITEM] = SlicedImage(SHEET_ITEM, 33 * t, 0, 30, 30);
    }

    // ------------------------------------------------------------
    // category 3 : enemy
    // original x1 = 3
    // ------------------------------------------------------------
    m_Images[ID_ENEMY_0][CAT_ENEMY]   = SlicedImage(SHEET_ENEMY, 33 * 0, 0, 30, 30);
    m_Images[ID_ENEMY_1][CAT_ENEMY]   = SlicedImage(SHEET_ENEMY, 33 * 1, 0, 30, 43);
    m_Images[ID_ENEMY_2][CAT_ENEMY]   = SlicedImage(SHEET_ENEMY, 33 * 2, 0, 30, 30);
    m_Images[ID_ENEMY_3][CAT_ENEMY]   = SlicedImage(SHEET_ENEMY, 33 * 3, 0, 30, 44);
    m_Images[ID_ENEMY_4][CAT_ENEMY]   = SlicedImage(SHEET_ENEMY, 33 * 4, 0, 33, 35);

    m_Images[ID_ENEMY_5][CAT_ENEMY]   = SlicedImage(SHEET_OMAKE2, 0, 0, 37, 55);
    m_Images[ID_ENEMY_6][CAT_ENEMY]   = SlicedImage(SHEET_OMAKE2, 38 * 2, 0, 36, 50);
    m_Images[ID_ENEMY_150][CAT_ENEMY] = SlicedImage(SHEET_OMAKE2, 38 * 2 + 37 * 2, 0, 36, 50);

    m_Images[ID_ENEMY_7][CAT_ENEMY]   = SlicedImage(SHEET_ENEMY, 33 * 6 + 1, 0, 32, 32);

    m_Images[ID_ENEMY_8][CAT_ENEMY]   = SlicedImage(SHEET_OMAKE2, 38 * 2 + 37 * 3, 0, 37, 47);
    m_Images[ID_ENEMY_151][CAT_ENEMY] = SlicedImage(SHEET_OMAKE2, 38 * 3 + 37 * 3, 0, 37, 47);

    m_Images[ID_ENEMY_9][CAT_ENEMY]   = SlicedImage(SHEET_ENEMY, 33 * 7 + 1, 0, 26, 30);
    m_Images[ID_ENEMY_10][CAT_ENEMY]  = SlicedImage(SHEET_OMAKE, 214, 0, 46, 16);

    m_Images[ID_ENEMY_30][CAT_ENEMY]  = SlicedImage(SHEET_OMAKE2, 0, 56, 30, 36);
    m_Images[ID_ENEMY_155][CAT_ENEMY] = SlicedImage(SHEET_OMAKE2, 31 * 3, 56, 30, 36);
    m_Images[ID_ENEMY_31][CAT_ENEMY]  = SlicedImage(SHEET_OMAKE, 50, 74, 49, 79);

    m_Images[ID_ENEMY_80][CAT_ENEMY]  = SlicedImage(SHEET_BACKGROUND, 151, 31, 70, 40);
    m_Images[ID_ENEMY_81][CAT_ENEMY]  = SlicedImage(SHEET_BACKGROUND, 151, 72, 70, 40);
    m_Images[ID_ENEMY_130][CAT_ENEMY] = SlicedImage(SHEET_BACKGROUND, 151 + 71, 72, 70, 40);

    m_Images[ID_ENEMY_82][CAT_ENEMY]  = SlicedImage(SHEET_BLOCK2, 33 * 1, 0, 30, 30);
    m_Images[ID_ENEMY_83][CAT_ENEMY]  = SlicedImage(SHEET_OMAKE, 0, 0, 49, 48);
    m_Images[ID_ENEMY_84][CAT_ENEMY]  = SlicedImage(SHEET_ENEMY, 33 * 5 + 1, 0, 30, 30);

    m_Images[ID_ENEMY_86][CAT_ENEMY]  = SlicedImage(SHEET_OMAKE, 102, 66, 49, 59);
    m_Images[ID_ENEMY_152][CAT_ENEMY] = SlicedImage(SHEET_OMAKE, 152, 66, 49, 59);

    m_Images[ID_ENEMY_90][CAT_ENEMY]  = SlicedImage(SHEET_OMAKE, 102, 0, 64, 63);

    m_Images[ID_ENEMY_100][CAT_ENEMY] = SlicedImage(SHEET_ITEM, 33 * 1, 0, 30, 30);
    m_Images[ID_ENEMY_101][CAT_ENEMY] = SlicedImage(SHEET_ITEM, 33 * 7, 0, 30, 30);
    m_Images[ID_ENEMY_102][CAT_ENEMY] = SlicedImage(SHEET_ITEM, 33 * 3, 0, 30, 30);
    m_Images[ID_ENEMY_105][CAT_ENEMY] = SlicedImage(SHEET_ITEM, 33 * 5, 0, 30, 30);
    m_Images[ID_ENEMY_110][CAT_ENEMY] = SlicedImage(SHEET_ITEM, 33 * 4, 0, 30, 30);

    // ------------------------------------------------------------
    // category 4 : background
    // original x1 = 4
    // ------------------------------------------------------------
    m_Images[ID_BG_0][CAT_BACKGROUND]  = SlicedImage(SHEET_BACKGROUND, 0, 0, 150, 90);
    m_Images[ID_BG_1][CAT_BACKGROUND]  = SlicedImage(SHEET_BACKGROUND, 151, 0, 65, 29);
    m_Images[ID_BG_2][CAT_BACKGROUND]  = SlicedImage(SHEET_BACKGROUND, 151, 31, 70, 40);
    m_Images[ID_BG_3][CAT_BACKGROUND]  = SlicedImage(SHEET_BACKGROUND, 0, 91, 100, 90);
    m_Images[ID_BG_4][CAT_BACKGROUND]  = SlicedImage(SHEET_BACKGROUND, 151, 113, 51, 29);
    m_Images[ID_BG_5][CAT_BACKGROUND]  = SlicedImage(SHEET_BACKGROUND, 222, 0, 28, 60);
    m_Images[ID_BG_6][CAT_BACKGROUND]  = SlicedImage(SHEET_BACKGROUND, 151, 143, 90, 40);
    m_Images[ID_BG_30][CAT_BACKGROUND] = SlicedImage(SHEET_BACKGROUND, 293, 0, 149, 90);
    m_Images[ID_BG_31][CAT_BACKGROUND] = SlicedImage(SHEET_BACKGROUND, 293, 92, 64, 29);

    // checkpoint flag
    m_Images[ID_BG_20][CAT_BACKGROUND] = SlicedImage(SHEET_BACKGROUND, 40, 182, 40, 60);

    // ------------------------------------------------------------
    // sounds / music
    // original loadg.cpp used .ogg, but you asked to switch to .mp3
    // ------------------------------------------------------------
    m_Sounds[1]  = std::make_shared<Util::SFX>(RESOURCE_DIR "assets/SE/jump.mp3");
    m_Sounds[3]  = std::make_shared<Util::SFX>(RESOURCE_DIR "assets/SE/brockbreak.mp3");
    m_Sounds[4]  = std::make_shared<Util::SFX>(RESOURCE_DIR "assets/SE/coin.mp3");
    m_Sounds[5]  = std::make_shared<Util::SFX>(RESOURCE_DIR "assets/SE/humi.mp3");
    m_Sounds[6]  = std::make_shared<Util::SFX>(RESOURCE_DIR "assets/SE/koura.mp3");
    m_Sounds[7]  = std::make_shared<Util::SFX>(RESOURCE_DIR "assets/SE/dokan.mp3");
    m_Sounds[8]  = std::make_shared<Util::SFX>(RESOURCE_DIR "assets/SE/brockkinoko.mp3");
    m_Sounds[9]  = std::make_shared<Util::SFX>(RESOURCE_DIR "assets/SE/powerup.mp3");
    m_Sounds[10] = std::make_shared<Util::SFX>(RESOURCE_DIR "assets/SE/kirra.mp3");
    m_Sounds[11] = std::make_shared<Util::SFX>(RESOURCE_DIR "assets/SE/goal.mp3");
    m_Sounds[12] = std::make_shared<Util::SFX>(RESOURCE_DIR "assets/SE/death.mp3");
    m_Sounds[13] = std::make_shared<Util::SFX>(RESOURCE_DIR "assets/SE/Pswitch.mp3");
    m_Sounds[14] = std::make_shared<Util::SFX>(RESOURCE_DIR "assets/SE/jumpBlock.mp3");
    m_Sounds[15] = std::make_shared<Util::SFX>(RESOURCE_DIR "assets/SE/hintBlock.mp3");
    m_Sounds[16] = std::make_shared<Util::SFX>(RESOURCE_DIR "assets/SE/4-clear.mp3");
    m_Sounds[17] = std::make_shared<Util::SFX>(RESOURCE_DIR "assets/SE/allclear.mp3");
    m_Sounds[18] = std::make_shared<Util::SFX>(RESOURCE_DIR "assets/SE/tekifire.mp3");

    m_Musics[1] = std::make_shared<Util::BGM>(RESOURCE_DIR "assets/BGM/field.mp3");
    m_Musics[2] = std::make_shared<Util::BGM>(RESOURCE_DIR "assets/BGM/dungeon.mp3");
    m_Musics[3] = std::make_shared<Util::BGM>(RESOURCE_DIR "assets/BGM/star4.mp3");
    m_Musics[4] = std::make_shared<Util::BGM>(RESOURCE_DIR "assets/BGM/castle.mp3");
    m_Musics[5] = std::make_shared<Util::BGM>(RESOURCE_DIR "assets/BGM/puyo.mp3");

    LOG_INFO("Resource Loading Complete.");
}

std::shared_ptr<Core::Drawable> ResourceManager::SlicedImage(
    const int sheetIndex,
    const int x,
    const int y,
    const int w,
    const int h,
    const bool useColorKey
) const {
    if (sheetIndex < 0 || sheetIndex >= 51 || !m_Sheets[sheetIndex]) {
        return nullptr;
    }

    SDL_Surface* sheet = m_Sheets[sheetIndex].get();

    if (x < 0 || y < 0 || w <= 0 || h <= 0 || x + w > sheet->w || y + h > sheet->h) {
        LOG_ERROR(
            "Invalid slice: sheetIndex={}, path={}, rect=({}, {}, {}, {}), sheetSize=({}, {})",
            sheetIndex, m_SheetPaths[sheetIndex], x, y, w, h, sheet->w, sheet->h
        );
        return nullptr;
    }

    SDL_Surface* slice = SDL_CreateRGBSurface(
        0,
        w,
        h,
        32,
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
        0xff000000, 0x00ff0000, 0x0000ff00, 0x000000ff
#else
        0x000000ff, 0x0000ff00, 0x00ff0000, 0xff000000
#endif
    );

    if (!slice) {
        return nullptr;
    }

    const SDL_Rect srcRect = {x, y, w, h};
    SDL_BlitSurface(sheet, &srcRect, slice, nullptr);

    if (useColorKey) {
        SDL_SetColorKey(
            slice,
            SDL_TRUE,
            SDL_MapRGB(slice->format, kColorKeyR, kColorKeyG, kColorKeyB)
        );
    }

    auto sharedSlice = std::shared_ptr<SDL_Surface>(slice, SDL_FreeSurface);
    return std::make_shared<SurfaceImage>(sharedSlice);
}

std::shared_ptr<Core::Drawable> ResourceManager::CreatePipeTileImage(const bool topSegment) const {
    SDL_Surface* surface = SDL_CreateRGBSurface(
        0,
        60,
        30,
        32,
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
        0xff000000, 0x00ff0000, 0x0000ff00, 0x000000ff
#else
        0x000000ff, 0x0000ff00, 0x00ff0000, 0xff000000
#endif
    );

    if (!surface) {
        return nullptr;
    }

    const Uint32 transparent = SDL_MapRGB(surface->format, kColorKeyR, kColorKeyG, kColorKeyB);
    const Uint32 black = SDL_MapRGB(surface->format, 0, 0, 0);
    const Uint32 green = SDL_MapRGB(surface->format, 0, 230, 0);
    const Uint32 darkGreen = SDL_MapRGB(surface->format, 0, 170, 0);
    const Uint32 highlight = SDL_MapRGB(surface->format, 150, 255, 150);

    SDL_FillRect(surface, nullptr, transparent);
    SDL_SetColorKey(surface, SDL_TRUE, transparent);

    if (topSegment) {
        FillRect(surface, {0, 0, 60, 11}, green);
        FillRect(surface, {4, 10, 52, 20}, darkGreen);
        FillRect(surface, {5, 2, 8, 26}, highlight);
        FillRect(surface, {0, 0, 60, 1}, black);
        FillRect(surface, {0, 10, 60, 1}, black);
        FillRect(surface, {0, 0, 1, 11}, black);
        FillRect(surface, {59, 0, 1, 11}, black);
        FillRect(surface, {4, 10, 1, 20}, black);
        FillRect(surface, {55, 10, 1, 20}, black);
    } else {
        FillRect(surface, {4, 0, 52, 30}, darkGreen);
        FillRect(surface, {5, 0, 8, 30}, highlight);
        FillRect(surface, {4, 0, 1, 30}, black);
        FillRect(surface, {55, 0, 1, 30}, black);
    }

    auto sharedSurface = std::shared_ptr<SDL_Surface>(surface, SDL_FreeSurface);
    return std::make_shared<SurfaceImage>(sharedSurface);
}
