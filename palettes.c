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
{PAL_RGB, "Honey Toast", "Warm, buttery yellows and caramelized browns.", {{255, 215, 0}, {218, 165, 32}, {139, 69, 19}, {255, 250, 205}, {210, 180, 140}}, {0}, {0}},
{PAL_RGB, "Chai Spice", "Cinnamon, cardamom, and steeped black tea -- a warm mug for cold debugging nights.", {{92, 51, 23}, {155, 118, 83}, {245, 222, 179}, {74, 44, 23}, {214, 133, 55}}, {0}, {0}},
{PAL_RGB, "Blueberry Scone", "Deep blueberry purples folded into a buttery, crumbly crust.", {{40, 43, 79}, {88, 80, 140}, {245, 245, 220}, {176, 141, 87}, {216, 191, 216}}, {0}, {0}},
{PAL_RGB, "Caramel Macchiato", "Caramel drizzle over milk foam, with a dark espresso base to keep you honest.", {{193, 124, 41}, {255, 248, 220}, {58, 35, 20}, {210, 105, 30}, {222, 184, 135}}, {0}, {0}}
};

// 2. Retro-Future (Wild)
static const Palette retro_palettes[] = {
    {PAL_RGB, "Vaporwave Dreams", "Electric cyan and hot pink for maximum Linux ricing.", {{0, 255, 255}, {255, 105, 180}, {148, 0, 211}, {255, 255, 153}, {255, 0, 255}}, {0}, {0}},
    {PAL_RGB, "80s Arcade", "High-saturation neon to blast you back to 1985.", {{0, 0, 255}, {255, 49, 49}, {57, 25, 84}, {57, 255, 20}, {255, 255, 0}}, {0}, {0}},
    {PAL_RGB, "Glitched Matrix", "Classic terminal green with a healthy dose of digital artifacts.", {{0, 255, 0}, {0, 50, 0}, {255, 0, 255}, {224, 255, 255}, {57, 255, 20}}, {0}, {0}},
    {PAL_RGB, "System Failure", "Panic-inducing reds and high-contrast alert yellows.", {{139, 0, 0}, {255, 0, 0}, {255, 255, 0}, {0, 0, 0}, {255, 255, 255}}, {0}, {0}},
{PAL_RGB, "Cyber Deck", "The classic green-on-black, but with hardware-orange accents.", {{0, 255, 65}, {0, 59, 0}, {255, 165, 0}, {32, 32, 32}, {200, 200, 200}}, {0}, {0}},
{PAL_RGB, "Plasma Leak", "Electric purples and radioactive blues.", {{106, 13, 173}, {177, 156, 217}, {0, 191, 255}, {0, 0, 128}, {240, 248, 255}}, {0}, {0}},
{PAL_RGB, "Laser Grid", "Neon grid-lines racing into an infinite digital horizon.", {{8, 8, 26}, {0, 229, 255}, {255, 111, 0}, {230, 230, 255}, {20, 20, 60}}, {0}, {0}},
{PAL_RGB, "Chrome Sunset", "Polished chrome catching the last light of a synthwave sunset.", {{255, 94, 77}, {255, 154, 0}, {255, 206, 84}, {186, 104, 200}, {58, 12, 84}}, {0}, {0}},
{PAL_RGB, "Holotape", "Chromatic aberration and warm static hiss from a well-loved VHS tape.", {{20, 20, 20}, {255, 0, 150}, {0, 229, 255}, {200, 200, 200}, {255, 225, 0}}, {0}, {0}}
};

// 3. Overgrown (Nature/Cozy)
static const Palette overgrown_palettes[] = {
    {PAL_RGB, "Enchanted Moss", "Abandoned greenhouse vibes to keep your code organic.", {{128, 128, 0}, {80, 200, 120}, {245, 245, 220}, {173, 216, 230}, {1, 50, 32}}, {0}, {0}},
    {PAL_RGB, "Autumn Embers", "Smoky grey and burnt orange for a cozy fireside feeling.", {{204, 85, 0}, {255, 219, 88}, {101, 67, 33}, {112, 128, 144}, {226, 88, 34}}, {0}, {0}},
    {PAL_RGB, "Rainy Window", "Deep slate blues and streetlamp reflections.", {{47, 79, 79}, {119, 136, 153}, {255, 179, 71}, {176, 224, 230}, {54, 69, 79}}, {0}, {0}},
    {PAL_RGB, "Midnight Garden", "Moonlit flowers and shadowy indigo foliage.", {{25, 25, 112}, {75, 0, 130}, {147, 112, 219}, {34, 139, 34}, {0, 0, 0}}, {0}, {0}},
{PAL_RGB, "Bioluminescent", "Glowing mushrooms in the dark damp earth.", {{0, 255, 255}, {0, 128, 128}, {47, 79, 79}, {127, 255, 212}, {0, 206, 209}}, {0}, {0}},
{PAL_RGB, "Ancient Ruins", "Cracked stone greys and mossy emerald greens.", {{105, 105, 105}, {169, 169, 169}, {0, 100, 0}, {107, 142, 35}, {211, 211, 211}}, {0}, {0}},
{PAL_RGB, "Foggy Marsh", "Low mist over still water and reeds that never quite dry.", {{74, 90, 79}, {150, 160, 150}, {40, 54, 44}, {189, 199, 180}, {94, 110, 84}}, {0}, {0}},
{PAL_RGB, "Petrichor", "That first-rain smell, rendered in wet clay and rinsed leaves.", {{89, 66, 50}, {143, 111, 74}, {104, 131, 93}, {198, 198, 180}, {58, 44, 34}}, {0}, {0}},
{PAL_RGB, "Canopy Shade", "Sunlight filtering green through a dense, layered canopy.", {{21, 41, 26}, {58, 92, 58}, {143, 179, 109}, {247, 222, 127}, {13, 23, 16}}, {0}, {0}}
};

// 4. Candy Shop (Cute)
static const Palette candy_palettes[] = {
    {PAL_RGB, "Bubblegum Pop", "High-saturation sugar rush for vibrant ASCII icons.", {{135, 206, 235}, {255, 193, 204}, {255, 255, 255}, {255, 105, 180}, {255, 255, 153}}, {0}, {0}},
    {PAL_RGB, "Sour Apple", "Sharp, sour, and intensely electric.", {{57, 255, 20}, {255, 244, 79}, {191, 0, 255}, {15, 255, 80}, {248, 248, 255}}, {0}, {0}},
    {PAL_RGB, "Cotton Candy", "Perfectly balanced soft pink and soft blue.", {{255, 182, 193}, {173, 216, 230}, {255, 255, 255}, {230, 230, 250}, {255, 204, 229}}, {0}, {0}},
{PAL_RGB, "Lemon Drop", "Tart, tangy, and dusted with just enough sugar to survive it.", {{255, 235, 59}, {255, 255, 255}, {255, 193, 7}, {129, 212, 250}, {255, 241, 118}}, {0}, {0}},
{PAL_RGB, "Grape Fizz", "Fizzy purple soda candy that stains your tongue for hours.", {{123, 31, 162}, {206, 147, 216}, {255, 255, 255}, {74, 20, 140}, {186, 104, 200}}, {0}, {0}},
{PAL_RGB, "Peppermint Twist", "A classic red-and-white swirl with a cool minty bite.", {{211, 47, 47}, {255, 255, 255}, {255, 205, 210}, {183, 28, 28}, {224, 242, 241}}, {0}, {0}},
{PAL_RGB, "Rock Candy", "Jagged crystal sugar in every color, best enjoyed one shard at a time.", {{255, 138, 101}, {129, 212, 250}, {255, 241, 118}, {244, 143, 177}, {255, 255, 255}}, {0}, {0}}
};

// 5. Ethereal (Special/Themes)
static const Palette ethereal_palettes[] = {
    {PAL_RGB, "Opal Essence", "Light, airy, and delicately iridescent.", {{253, 226, 228}, {202, 223, 244}, {213, 232, 212}, {250, 240, 230}, {230, 230, 250}}, {0}, {0}},
    {PAL_RGB, "Stardust", "Deep charcoal sky twinkling with silver and pale gold.", {{54, 69, 79}, {192, 192, 192}, {238, 232, 170}, {0, 0, 128}, {248, 248, 255}}, {0}, {0}},
    {PAL_RGB, "Pearlescent", "Soft creams and off-whites with a hint of shell pink.", {{248, 244, 230}, {255, 253, 208}, {255, 228, 225}, {220, 220, 220}, {245, 245, 220}}, {0}, {0}},
{PAL_RGB, "Moonveil", "A thin silver veil drawn across a sleeping moon.", {{230, 230, 250}, {192, 192, 192}, {70, 80, 110}, {248, 248, 255}, {176, 196, 222}}, {0}, {0}},
{PAL_RGB, "Aurora Whisper", "Faint curtains of green and violet light, barely there.", {{0, 201, 167}, {123, 104, 238}, {230, 230, 250}, {46, 204, 113}, {25, 25, 50}}, {0}, {0}},
{PAL_RGB, "Celestial Dust", "Scattered stardust settling slowly through a quiet nebula.", {{25, 25, 50}, {123, 104, 238}, {255, 215, 0}, {192, 192, 255}, {70, 70, 110}}, {0}, {0}},
{PAL_RGB, "Seafoam Mirage", "A pale, dreamlike shimmer where the sea meets the sky.", {{209, 242, 235}, {178, 223, 219}, {255, 255, 255}, {129, 199, 212}, {224, 247, 250}}, {0}, {0}}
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
    {PAL_RGB, "Enchanted Forest", "Deep noctalia-adjacent greens of the ancient woods.", {{8, 28, 21}, {27, 67, 50}, {45, 106, 79}, {82, 183, 136}, {183, 228, 199}}, {0}, {0}},
{PAL_RGB, "Golden Hour", "That fleeting warm light right before the sun dips below the horizon.", {{255, 183, 77}, {255, 138, 101}, {255, 224, 130}, {230, 126, 34}, {255, 245, 157}}, {0}, {0}},
{PAL_RGB, "Volcanic Ash", "Smoldering embers glowing beneath a blanket of grey ash.", {{44, 44, 44}, {94, 94, 94}, {211, 47, 47}, {255, 111, 0}, {20, 20, 20}}, {0}, {0}},
{PAL_RGB, "Coral Reef", "Vivid coral and turquoise, teeming with color beneath the surface.", {{255, 111, 97}, {6, 182, 193}, {255, 206, 84}, {72, 201, 176}, {247, 220, 111}}, {0}, {0}}
};

// 7. ANSI Tools
static const Palette ansi_palettes[] = {
    {PAL_ANSI, "ANSI Basics", "The standard 8-color terminal fundamentals.", {{0}}, {RED, YEL, GRN, BLU, MAG}, {"RED", "YEL", "GRN", "BLU", "MAG"}},
    {PAL_ANSI, "ANSI Intense", "High-intensity macros for popping foregrounds.", {{0}}, {HRED, HYEL, HGRN, HBLU, HMAG}, {"HRED", "HYEL", "HGRN", "HBLU", "HMAG"}},
    {PAL_ANSI, "ANSI Bold", "Thick, bold attributes applied directly to the codes.", {{0}}, {BRED, BYEL, BGRN, BBLU, BMAG}, {"BRED", "BYEL", "BGRN", "BBLU", "BMAG"}},
    {PAL_ANSI, "ANSI Underline", "Underlined terminal text macros.", {{0}}, {URED, UYEL, UGRN, UBLU, UMAG}, {"URED", "UYEL", "UGRN", "UBLU", "UMAG"}},
    {PAL_ANSI, "ANSI Cyber", "A collection of cyans and blues for a hacker aesthetic.", {{0}}, {CYN, HCYN, BCYN, UCYN, BLU}, {"CYN", "HCYN", "BCYN", "UCYN", "BLU"}},
    {PAL_ANSI, "ANSI Monochrome", "Pure greyscale transitions using terminal macros.", {{0}}, {BLK, HBLK, WHT, HWHT, BWHT}, {"BLK", "HBLK", "WHT", "HWHT", "BWHT"}},
    {PAL_ANSI, "ANSI Rainbow", "A cycle through the full ANSI spectrum, one classic hue per swatch.", {{0}}, {RED, YEL, GRN, CYN, MAG}, {"RED", "YEL", "GRN", "CYN", "MAG"}},
    {PAL_ANSI, "ANSI Sunset", "Bold and intense reds bleeding into gold for a blazing terminal sunset.", {{0}}, {BRED, HRED, BYEL, HYEL, BMAG}, {"BRED", "HRED", "BYEL", "HYEL", "BMAG"}}
};

// 8. Ricing & Themes (Cute)
static const Palette ricing_palettes[] = {
    {PAL_RGB, "Dracula's Bride", "A gothic twist on the famous dark theme.", {{40, 42, 54}, {255, 121, 198}, {189, 147, 249}, {139, 233, 253}, {80, 250, 123}}, {0}, {0}},
    {PAL_RGB, "Nordic Winter", "Frosty, dim, and extremely clean.", {{46, 52, 64}, {136, 192, 208}, {129, 161, 193}, {236, 239, 244}, {76, 86, 106}}, {0}, {0}},
    {PAL_RGB, "Gruvbox Grove", "Retro 'groove' with warm, earthy terminal colors.", {{40, 40, 40}, {251, 73, 52}, {184, 187, 38}, {250, 189, 47}, {131, 165, 152}}, {0}, {0}},
{PAL_RGB, "Catppuccin Mocha", "Soothing pastels on a dark mocha base -- a rice-grid favorite.", {{30, 30, 46}, {203, 166, 247}, {250, 179, 135}, {166, 227, 161}, {137, 180, 250}}, {0}, {0}},
{PAL_RGB, "Tokyo Night", "Neon-tinted city lights glimpsed through a rain-streaked window.", {{26, 27, 38}, {122, 162, 247}, {187, 154, 247}, {125, 207, 255}, {247, 118, 142}}, {0}, {0}},
{PAL_RGB, "Everforest", "Muted forest greens for terminals that'd rather not strain your eyes.", {{45, 53, 59}, {167, 192, 128}, {219, 188, 127}, {230, 152, 117}, {131, 192, 146}}, {0}, {0}},
{PAL_RGB, "Rose Pine", "Soho vibes and cosy candlelight, dressed in dusty rose and gold.", {{25, 23, 36}, {235, 111, 146}, {246, 193, 119}, {156, 207, 216}, {196, 167, 231}}, {0}, {0}}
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
