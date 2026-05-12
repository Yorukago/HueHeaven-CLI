#include "huehaven.h"

/* ANSI foreground escape fragments (used by ansi_palettes below) */
#define RED  "\033[31m"
#define GRN  "\033[32m"
#define YEL  "\033[33m"
#define BLU  "\033[34m"
#define MAG  "\033[35m"
#define HRED "\033[91m"
#define HGRN "\033[92m"
#define HYEL "\033[93m"
#define HBLU "\033[94m"
#define HMAG "\033[95m"
#define BRED "\033[1;31m"
#define BGRN "\033[1;32m"
#define BYEL "\033[1;33m"
#define BBLU "\033[1;34m"
#define BMAG "\033[1;35m"
#define URED "\033[4;31m"
#define UGRN "\033[4;32m"
#define UYEL "\033[4;33m"
#define UBLU "\033[4;34m"
#define UMAG "\033[4;35m"
#define CYN  "\033[36m"
#define HCYN "\033[96m"
#define BCYN "\033[1;36m"
#define UCYN "\033[4;36m"
#define BLK  "\033[30m"
#define HBLK "\033[90m"
#define WHT  "\033[37m"
#define HWHT "\033[97m"
#define BWHT "\033[1;37m"

// 1. Café & Bakery (Cozy)
static const Palette cafe_palettes[] = {
    {PAL_RGB, "Matcha Latte", "A soothing blend of greens for calm debugging.", {{40, 54, 24}, {138, 154, 91}, {168, 184, 121}, {245, 245, 220}, {139, 90, 43}}, {0}, {0}},
    {PAL_RGB, "Strawberry Mochi", "Sweet, dusty rose tones that melt away screen fatigue.", {{180, 131, 141}, {255, 182, 193}, {250, 240, 230}, {199, 21, 133}, {255, 245, 238}}, {0}, {0}},
    {PAL_RGB, "Iced Taro", "Cool lavenders and condensed milk for late-night focus.", {{181, 168, 213}, {136, 110, 166}, {255, 250, 240}, {220, 208, 255}, {90, 73, 110}}, {0}, {0}},
    {PAL_RGB, "Espresso Shot", "Dark roasted browns with a golden crema highlight.", {{44, 24, 16}, {92, 64, 51}, {111, 78, 55}, {193, 154, 107}, {245, 245, 220}}, {0}, {0}},
{PAL_RGB, "Lavender Tea", "Calming floral purples and misty grey steam.", {{150, 120, 182}, {190, 170, 210}, {230, 230, 250}, {112, 128, 144}, {255, 250, 250}}, {0}, {0}},
{PAL_RGB, "Honey Toast", "Warm, buttery yellows and caramelized browns.", {{255, 215, 0}, {218, 165, 32}, {139, 69, 19}, {255, 250, 205}, {210, 180, 140}}, {0}, {0}}
};

// 2. Retro-Future (Wild)
static const Palette retro_palettes[] = {
    {PAL_RGB, "Vaporwave Dreams", "Electric cyan and hot pink for maximum Linux ricing.", {{0, 255, 255}, {255, 105, 180}, {148, 0, 211}, {255, 255, 153}, {255, 0, 255}}, {0}, {0}},
    {PAL_RGB, "80s Arcade", "High-saturation neon to blast you back to 1985.", {{0, 0, 255}, {255, 49, 49}, {57, 25, 84}, {57, 255, 20}, {255, 255, 0}}, {0}, {0}},
    {PAL_RGB, "Glitched Matrix", "Classic terminal green with a healthy dose of digital artifacts.", {{0, 255, 0}, {0, 50, 0}, {255, 0, 255}, {224, 255, 255}, {57, 255, 20}}, {0}, {0}},
    {PAL_RGB, "System Failure", "Panic-inducing reds and high-contrast alert yellows.", {{139, 0, 0}, {255, 0, 0}, {255, 255, 0}, {0, 0, 0}, {255, 255, 255}}, {0}, {0}},
{PAL_RGB, "Cyber Deck", "The classic green-on-black, but with hardware-orange accents.", {{0, 255, 65}, {0, 59, 0}, {255, 165, 0}, {32, 32, 32}, {200, 200, 200}}, {0}, {0}},
{PAL_RGB, "Plasma Leak", "Electric purples and radioactive blues.", {{106, 13, 173}, {177, 156, 217}, {0, 191, 255}, {0, 0, 128}, {240, 248, 255}}, {0}, {0}}
};

// 3. Overgrown (Nature/Cozy)
static const Palette overgrown_palettes[] = {
    {PAL_RGB, "Enchanted Moss", "Abandoned greenhouse vibes to keep your code organic.", {{128, 128, 0}, {80, 200, 120}, {245, 245, 220}, {173, 216, 230}, {1, 50, 32}}, {0}, {0}},
    {PAL_RGB, "Autumn Embers", "Smoky grey and burnt orange for a cozy fireside feeling.", {{204, 85, 0}, {255, 219, 88}, {101, 67, 33}, {112, 128, 144}, {226, 88, 34}}, {0}, {0}},
    {PAL_RGB, "Rainy Window", "Deep slate blues and streetlamp reflections.", {{47, 79, 79}, {119, 136, 153}, {255, 179, 71}, {176, 224, 230}, {54, 69, 79}}, {0}, {0}},
    {PAL_RGB, "Midnight Garden", "Moonlit flowers and shadowy indigo foliage.", {{25, 25, 112}, {75, 0, 130}, {147, 112, 219}, {34, 139, 34}, {0, 0, 0}}, {0}, {0}},
{PAL_RGB, "Bioluminescent", "Glowing mushrooms in the dark damp earth.", {{0, 255, 255}, {0, 128, 128}, {47, 79, 79}, {127, 255, 212}, {0, 206, 209}}, {0}, {0}},
{PAL_RGB, "Ancient Ruins", "Cracked stone greys and mossy emerald greens.", {{105, 105, 105}, {169, 169, 169}, {0, 100, 0}, {107, 142, 35}, {211, 211, 211}}, {0}, {0}}
};

// 4. Candy Shop (Cute)
static const Palette candy_palettes[] = {
    {PAL_RGB, "Bubblegum Pop", "High-saturation sugar rush for vibrant ASCII icons.", {{135, 206, 235}, {255, 193, 204}, {255, 255, 255}, {255, 105, 180}, {255, 255, 153}}, {0}, {0}},
    {PAL_RGB, "Sour Apple", "Sharp, sour, and intensely electric.", {{57, 255, 20}, {255, 244, 79}, {191, 0, 255}, {15, 255, 80}, {248, 248, 255}}, {0}, {0}},
    {PAL_RGB, "Cotton Candy", "Perfectly balanced soft pink and soft blue.", {{255, 182, 193}, {173, 216, 230}, {255, 255, 255}, {230, 230, 250}, {255, 204, 229}}, {0}, {0}}
};

// 5. Ethereal (Special/Themes)
static const Palette ethereal_palettes[] = {
    {PAL_RGB, "Opal Essence", "Light, airy, and delicately iridescent.", {{253, 226, 228}, {202, 223, 244}, {213, 232, 212}, {250, 240, 230}, {230, 230, 250}}, {0}, {0}},
    {PAL_RGB, "Stardust", "Deep charcoal sky twinkling with silver and pale gold.", {{54, 69, 79}, {192, 192, 192}, {238, 232, 170}, {0, 0, 128}, {248, 248, 255}}, {0}, {0}},
    {PAL_RGB, "Pearlescent", "Soft creams and off-whites with a hint of shell pink.", {{248, 244, 230}, {255, 253, 208}, {255, 228, 225}, {220, 220, 220}, {245, 245, 220}}, {0}, {0}}
};

// 6. Classic & Artist 
static const Palette classic_palettes[] = {
    {PAL_RGB, "Sunset Glow", "Warm, radiant, and gently fading into evening.", {{255, 126, 103}, {255, 163, 114}, {255, 194, 134}, {255, 230, 167}, {249, 248, 113}}, {0}, {0}},
    {PAL_RGB, "Desert Heat", "Dry, earthy tones baking under the midday sun.", {{204, 82, 45}, {230, 115, 63}, {242, 166, 90}, {245, 208, 126}, {247, 240, 166}}, {0}, {0}},
    {PAL_RGB, "Abyssal Trench", "Dark, crushing depths of the midnight zone.", {{4, 25, 46}, {13, 50, 77}, {32, 94, 133}, {66, 158, 166}, {123, 203, 186}}, {0}, {0}},
    {PAL_RGB, "Frozen Ocean", "Crisp, biting cold of the arctic waters.", {{20, 82, 119}, {39, 144, 176}, {120, 204, 208}, {194, 233, 230}, {237, 249, 248}}, {0}, {0}},
    {PAL_RGB, "Neon City", "A sprawling metropolis bathed in artificial light.", {{255, 0, 111}, {139, 0, 255}, {0, 240, 255}, {57, 255, 20}, {255, 255, 0}}, {0}, {0}},
    {PAL_RGB, "Retro Wave", "Cruising down the digital highway at midnight.", {{255, 108, 17}, {255, 56, 100}, {146, 83, 161}, {45, 197, 244}, {252, 238, 33}}, {0}, {0}},
    {PAL_RGB, "Pastel Dream", "A strawberry milk vibe that's incredibly soft.", {{255, 173, 173}, {255, 214, 165}, {253, 255, 182}, {202, 255, 191}, {155, 246, 255}}, {0}, {0}},
    {PAL_RGB, "Toxic Candy", "An acid trip of high-contrast wildness.", {{123, 44, 191}, {157, 78, 221}, {255, 0, 110}, {58, 134, 255}, {131, 242, 0}}, {0}, {0}},
    {PAL_RGB, "Coffee Shop", "Muted vintage hues for a calm working environment.", {{111, 78, 55}, {150, 123, 111}, {190, 155, 123}, {222, 184, 135}, {245, 222, 179}}, {0}, {0}},
    {PAL_RGB, "Enchanted Forest", "Deep noctalia-adjacent greens of the ancient woods.", {{8, 28, 21}, {27, 67, 50}, {45, 106, 79}, {82, 183, 136}, {183, 228, 199}}, {0}, {0}}
};

// 7. ANSI Tools
static const Palette ansi_palettes[] = {
    {PAL_ANSI, "ANSI Basics", "The standard 8-color terminal fundamentals.", {{0}}, {RED, YEL, GRN, BLU, MAG}, {"RED", "YEL", "GRN", "BLU", "MAG"}},
    {PAL_ANSI, "ANSI Intense", "High-intensity macros for popping foregrounds.", {{0}}, {HRED, HYEL, HGRN, HBLU, HMAG}, {"HRED", "HYEL", "HGRN", "HBLU", "HMAG"}},
    {PAL_ANSI, "ANSI Bold", "Thick, bold attributes applied directly to the codes.", {{0}}, {BRED, BYEL, BGRN, BBLU, BMAG}, {"BRED", "BYEL", "BGRN", "BBLU", "BMAG"}},
    {PAL_ANSI, "ANSI Underline", "Underlined terminal text macros.", {{0}}, {URED, UYEL, UGRN, UBLU, UMAG}, {"URED", "UYEL", "UGRN", "UBLU", "UMAG"}},
    {PAL_ANSI, "ANSI Cyber", "A collection of cyans and blues for a hacker aesthetic.", {{0}}, {CYN, HCYN, BCYN, UCYN, BLU}, {"CYN", "HCYN", "BCYN", "UCYN", "BLU"}},
    {PAL_ANSI, "ANSI Monochrome", "Pure greyscale transitions using terminal macros.", {{0}}, {BLK, HBLK, WHT, HWHT, BWHT}, {"BLK", "HBLK", "WHT", "HWHT", "BWHT"}}
};

// 8. Ricing & Themes (Cute)
static const Palette ricing_palettes[] = {
    {PAL_RGB, "Dracula's Bride", "A gothic twist on the famous dark theme.", {{40, 42, 54}, {255, 121, 198}, {189, 147, 249}, {139, 233, 253}, {80, 250, 123}}, {0}, {0}},
    {PAL_RGB, "Nordic Winter", "Frosty, dim, and extremely clean.", {{46, 52, 64}, {136, 192, 208}, {129, 161, 193}, {236, 239, 244}, {76, 86, 106}}, {0}, {0}},
    {PAL_RGB, "Gruvbox Grove", "Retro 'groove' with warm, earthy terminal colors.", {{40, 40, 40}, {251, 73, 52}, {184, 187, 38}, {250, 189, 47}, {131, 165, 152}}, {0}, {0}}
};

const Collection collections[] = {
    {"Café & Bakery", cafe_palettes, sizeof(cafe_palettes) / sizeof(cafe_palettes[0])},
    {"Retro-Future", retro_palettes, sizeof(retro_palettes) / sizeof(retro_palettes[0])},
    {"Overgrown", overgrown_palettes, sizeof(overgrown_palettes) / sizeof(overgrown_palettes[0])},
    {"Candy Shop", candy_palettes, sizeof(candy_palettes) / sizeof(candy_palettes[0])},
    {"Ethereal", ethereal_palettes, sizeof(ethereal_palettes) / sizeof(ethereal_palettes[0])},
    {"The Classics", classic_palettes, sizeof(classic_palettes) / sizeof(classic_palettes[0])},
    {"Ricing & Themes", ricing_palettes, sizeof(ricing_palettes) / sizeof(ricing_palettes[0])},
    {"ANSI Toolkit", ansi_palettes, sizeof(ansi_palettes) / sizeof(ansi_palettes[0])}
};

const int num_collections = sizeof(collections) / sizeof(collections[0]);
