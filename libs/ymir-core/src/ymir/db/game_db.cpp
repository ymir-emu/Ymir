#include <ymir/db/game_db.hpp>

#include <unordered_map>

namespace ymir::db {

using enum GameInfo::Flags;

// Table initially adapted from Mednafen, expanded with Ymir-specific issues
// https://github.com/libretro-mirrors/mednafen-git/blob/master/src/ss/db.cpp

// clang-format off
static const std::unordered_map<std::string_view, GameInfo> kGameInfosByCode = {
    // -------------------------------------------------------------------------
    // Requirements
    //
    // Games listed in this section require these flags to be active either because they need a specific cartridge or
    // because they rely on accurate behavior of certain components such as the SH-2 cache.

    {"MK-81088", {.flags = Cart_ROM_KOF95}},    // King of Fighters '95, The (Europe)
    {"T-3101G",  {.flags = Cart_ROM_KOF95}},    // King of Fighters '95, The (Japan)
    {"T-13308G", {.flags = Cart_ROM_Ultraman}}, // Ultraman - Hikari no Kyojin Densetsu (Japan)

    {"T-1521G",    {.flags = Cart_DRAM8Mbit}}, // Astra Superstars (Japan)
    {"T-9904G",    {.flags = Cart_DRAM8Mbit}}, // Cotton 2 (Japan)
    {"T-1217G",    {.flags = Cart_DRAM8Mbit}}, // Cyberbots (Japan)
    {"GS-9107",    {.flags = Cart_DRAM8Mbit}}, // Fighter's History Dynamite (Japan)
    {"T-20109G",   {.flags = Cart_DRAM8Mbit}}, // Friends (Japan)
    {"T-14411G",   {.flags = Cart_DRAM8Mbit}}, // Groove on Fight (Japan)
    {"T-7032H-50", {.flags = Cart_DRAM8Mbit}}, // Marvel Super Heroes (Europe)
    {"T-1215G",    {.flags = Cart_DRAM8Mbit}}, // Marvel Super Heroes (Japan)
    {"T-3111G",    {.flags = Cart_DRAM8Mbit}}, // Metal Slug (Japan)
    {"T-22205G",   {.flags = Cart_DRAM8Mbit}}, // NOel 3 (Japan)
    {"T-20114G",   {.flags = Cart_DRAM8Mbit}}, // Pia Carrot e Youkoso!! 2 (Japan)
    {"T-3105G",    {.flags = Cart_DRAM8Mbit}}, // Real Bout Garou Densetsu (Japan)
    {"T-3119G",    {.flags = Cart_DRAM8Mbit}}, // Real Bout Garou Densetsu Special (Japan)
    {"T-3116G",    {.flags = Cart_DRAM8Mbit}}, // Samurai Spirits - Amakusa Kourin (Japan)
    {"T-3104G",    {.flags = Cart_DRAM8Mbit}}, // Samurai Spirits - Zankurou Musouken (Japan)
    {"T-16509G",   {.flags = Cart_DRAM8Mbit}}, // Super Real Mahjong P7 (Japan)
    {"T-16510G",   {.flags = Cart_DRAM8Mbit}}, // Super Real Mahjong P7 (Japan)
    {"610636008",  {.flags = Cart_DRAM8Mbit}}, // Tech Saturn 1997.6 (Japan)
    {"T-3108G",    {.flags = Cart_DRAM8Mbit}}, // The King of Fighters '96 (Japan)
    {"T-3121G",    {.flags = Cart_DRAM8Mbit}}, // The King of Fighters '97 (Japan)
    {"T-1515G",    {.flags = Cart_DRAM8Mbit | ForceSH2Cache}}, // Waku Waku 7 (Japan)

    // FastBusTimings and FastMC68EC000 should be removed when overall timings are improved.
    {"T-1245G", {.flags = Cart_DRAM32Mbit | SlowVDP1}}, // Dungeons and Dragons Collection (Japan) -- occasionally glitched sprites [SlowVDP1]
    {"T-1248G", {.flags = Cart_DRAM32Mbit}}, // Final Fight Revenge (Japan)
    {"T-1238G", {.flags = Cart_DRAM32Mbit}}, // Marvel Super Heroes vs. Street Fighter (Japan)
    {"T-1230G", {.flags = Cart_DRAM32Mbit}}, // Pocket Fighter (Japan)
    {"T-1246G", {.flags = Cart_DRAM32Mbit}}, // Street Fighter Zero 3 (Japan)
    {"T-1229G", {.flags = Cart_DRAM32Mbit | FastBusTimings | FastMC68EC000}}, // Vampire Savior (Japan) -- freeze after Capcom logo [FastBusTimings]; freeze after Now Loading screen [FastMC68EC000]
    {"6106881", {.flags = Cart_DRAM32Mbit | FastBusTimings | FastMC68EC000}}, // Vampire Savior (Japan) (Demo) -- freeze after Capcom logo [FastBusTimings]; freeze after Now Loading screen [FastMC68EC000]
    {"T-1226G", {.flags = Cart_DRAM32Mbit | FastBusTimings}}, // X-Men vs. Street Fighter (Japan) -- boot back to BIOS after Capcom logo [FastBusTimings]

    {"T-1221H",  {.flags = FastBusTimings}}, // Resident Evil (USA) -- freeze on title screen
    {"MK-81092", {.flags = FastBusTimings}}, // Resident Evil (Europe) -- freeze on title screen
    {"T-1219G",  {.flags = FastBusTimings}}, // Bio Hazard (Japan) -- freeze on title screen

    {"T-16804G", {.flags = Cart_BackupRAM, .cartReason = "Required for saving games"}},   // Dezaemon 2 (Japan)
    {"GS-9197",  {.flags = Cart_BackupRAM, .cartReason = "Required for saving replays"}}, // Sega Ages - Galaxy Force II (Japan)

    // The RelaxedVDP2BitmapCPAccessChecks should be removed once overall system timings are improved to the point where
    // the VDP2 BGON disable doesn't occur while the VDP2 is still drawing the background layer with the FMVs.
    // This requires SCU DMAs to take longer to write to VDP2 VRAM.
    {"GS-9019",    {.flags = ForceSH2Cache}}, // Astal (Japan) -- crash at startup
    {"MK-81019",   {.flags = ForceSH2Cache}}, // Astal (USA) -- crash at startup
    {"MK-81501",   {.flags = ForceSH2Cache}}, // Baku Baku Animal - World Zookeeper Contest (Europe) -- freeze when trying to play FMVs from the Options menu
    {"MK-81304",   {.flags = ForceSH2Cache | RelaxedVDP2BitmapCPAccessChecks}}, // Dark Savior (USA, Europe) -- crash during intro cutscene
    {"T-22101G",   {.flags = ForceSH2Cache | RelaxedVDP2BitmapCPAccessChecks}}, // Dark Savior (Japan) -- crash during intro cutscene
    {"T-13305G",   {.flags = ForceSH2Cache}}, // Dragon Ball Z - Idainaru Dragon Ball Densetsu (Japan) -- black screen after starting a new game
    {"T-4304G",    {.flags = ForceSH2Cache}}, // No-appointment Gals Olympos (Japan) -- crash during spinning animation

    // -------------------------------------------------------------------------
    // Hacks
    //
    // These games need Ymir-specific workarounds to fix various issues.
    // The ultimate goal is to have no need for this list.

    // These need improved SH-2, bus, and other timings
    //{"GS-9172",    {.flags = ForceSH2Cache}}, // Chisato Moritaka - Watarase Bashi & Lala Sunshine (Japan) (Disc 1) -- crash at startup
    {"T-16103H",   {.flags = ForceSH2Cache}}, // Die Hard Trilogy (Europe, USA) -- black screen at startup
    {"GS-9123",    {.flags = ForceSH2Cache}}, // Die Hard Trilogy (Japan) -- black screen at startup
    {"T-4503G",    {.flags = ForceSH2Cache}}, // Dino Island (Japan) -- glitched palette due to SCU DMA parameters being overwritten before starting transfer of palette data
    {"GS-9184",    {.flags = ForceSH2Cache}}, // Dragon Force II (Japan) (Rev A) -- black screen (jump to 0) when entering 100 vs 100 battle
    {"T-23402G",   {.flags = ForceSH2Cache}}, // Hissatsu! (Japan) -- crash at startup
    //{"T-6002G",    {.flags = ForceSH2Cache}}, // Metal Fighter Miku (Japan) -- black screen after start menu
    //{"T-5013H",    {.flags = ForceSH2Cache}}, // Soviet Strike (Europe, France, Germany, USA) -- flickering VDP1 graphics
    //{"T-10621G",   {.flags = ForceSH2Cache}}, // Soviet Strike (Japan) -- flickering VDP1 graphics
    {"T-7001H-50", {.flags = ForceSH2Cache}}, // Spot Goes to Hollywood (Europe) -- glitched sprites due to poorly timed SCU DMA
    {"T-10301G",   {.flags = ForceSH2Cache}}, // Steamgear Mash (Japan) -- partially flickering sprites

    //{"MK-81804", {.flags = FastBusTimings}}, // Deep Fear (Europe, USA) -- freeze after the "April Fools!" voice line
    //{"GS-9189",  {.flags = FastBusTimings}}, // Deep Fear (Japan) -- freeze after the "April Fools!" voice line

    //{"T-7029H-50", {.flags = StallVDP1OnVRAMWrites}}, // Mega Man X3 (Europe) -- glitched sprites caused by VDP1 VRAM writes while drawing is active
    //{"T-1210G",    {.flags = StallVDP1OnVRAMWrites}}, // Rockman X3 (Japan) -- glitched sprites caused by VDP1 VRAM writes while drawing is active
    {"T-9504G",    {.flags = StallVDP1OnVRAMWrites}}, // Tokimeki Memorial - Forever with You (Japan) -- glitched sprites caused by VDP1 VRAM writes while drawing is active
    {"T-25412H-5", {.flags = StallVDP1OnVRAMWrites | SlowVDP1}}, // Z (Europe) -- corrupted/partially drawn pause menu sprites

    // These need accurate VDP1 timings
    {"T-18003G", {.flags = SlowVDP1}}, // 3D Baseball - The Majors (Japan) -- team name plates and announcer voice lines glitch out
    {"T-15906H", {.flags = SlowVDP1}}, // 3D Baseball (USA) -- team name plates and announcer voice lines glitch out
    {"T-24904G", {.flags = SlowVDP1}}, // Fishing Koushien II (Japan) -- expensive FMVs due to infinite loop drawing the same sprite over and over
    {"T-20002G", {.flags = SlowVDP1}}, // Funky Fantasy (Japan) -- expensive FMVs due to infinite loop drawing the same sprite over and over
    {"T-9513G",  {.flags = SlowVDP1}}, // Jikkyou Oshaberi Parodius - Forever with Me (Japan) -- no boot
    {"T-8102G",  {.flags = SlowVDP1}}, // NBA Jam Tournament Edition (Japan) -- partial text on main menu
    {"T-8102H",  {.flags = SlowVDP1}}, // NBA Jam Tournament Edition (USA) -- partial text on main menu
    {"T-32201G", {.flags = SkipEmptyVDP1Table}}, // Sekai no Shasou kara - I Swiss-hen - Alps Tozantetsudou no Tabi (Japan) -- runs invalid commands that break system clipping coordinates and abuses processing power

    // These need improved overall system timings. All of them result in FMVs being clipped.
    {"T-27901G",  {.flags = RelaxedVDP2BitmapCPAccessChecks}}, // Lunar - Silver Star Story (Japan)
    {"ST-27901G", {.flags = RelaxedVDP2BitmapCPAccessChecks}}, // Lunar - Silver Star Story (Japan) (Demo)
    {"GS-9088",   {.flags = RelaxedVDP2BitmapCPAccessChecks}}, // Mechanical Violator Hakaider - Last Judgement (Japan)
    {"T-2105G",   {.flags = RelaxedVDP2BitmapCPAccessChecks}}, // Shin Kaitei Gunkan - Koutetsu no Kodoku (Japan)

    // This is probably here to stay. Forever.
    {"T-23202G", {.flags = VirtuaGunJitter}}, // Death Crimson (Japan) -- needs jitter or else shots count as reloads

    // These need accurate SH-2 master/slave bus arbitration.
    {"T-38001G",  {.flags = StallMSH2OnSSH2Start}}, // Another Memories (Japan) -- stuck on a black screen at startup
    {"T-27810G",  {.flags = StallMSH2OnSSH2Start}}, // Device Reign (Japan) -- stuck on a black screen at startup
    {"T-27802G",  {.flags = StallMSH2OnSSH2Start}}, // Eternal Melody (Japan) (Rev A) -- stuck on a black screen at startup
    {"610616617", {.flags = StallMSH2OnSSH2Start}}, // Flash SegaSaturn Vol. 17 (Japan) -- Magical Drop III demo stuck on a black screen at startup
    {"T-19711G",  {.flags = StallMSH2OnSSH2Start}}, // Game de Seishun (Japan) (Rev A) -- stuck on a black screen at startup
    {"T-22303G",  {.flags = StallMSH2OnSSH2Start}}, // Ginga Eiyuu Densetsu Plus (Japan) -- stuck on a black screen after intro FMV
    {"T-19715G",  {.flags = StallMSH2OnSSH2Start}}, // Highschool Terra Story (Japan) -- stuck on a black screen at startup
    {"T-7645G",   {.flags = StallMSH2OnSSH2Start}}, // Ishin no Arashi (Japan) -- stuck on a black screen at startup
    {"T-14101G",  {.flags = StallMSH2OnSSH2Start}}, // Kamen Rider - Sakusen File 1 (Japan) -- stuck on a black screen at startup
    {"6106777",   {.flags = StallMSH2OnSSH2Start}}, // Machi (Japan) (Demo) -- stuck on a black screen at startup
    {"6106569",   {.flags = StallMSH2OnSSH2Start}}, // Magical Drop III - Toretate Zoukan-gou! (Japan) (Demo) -- stuck on a black screen at startup
    {"T-9115G",   {.flags = StallMSH2OnSSH2Start}}, // Murakoshi Seikai no Bakuchou Nihon Rettou (Japan) -- stuck on a black screen at startup
    {"6106692",   {.flags = StallMSH2OnSSH2Start}}, // Ninja Jajamaru-kun - Onigiri Ninpouchou Gold (Japan) (Demo) -- stuck on a black screen at startup
    {"T-1524G",   {.flags = StallMSH2OnSSH2Start}}, // Photo Genic (Japan) -- stuck on a black screen at startup
    {"T-19504G",  {.flags = StallMSH2OnSSH2Start}}, // Roommate - Ryouko in Summer Vacation (Japan) -- stuck on a black screen at startup
    {"T-13324G",  {.flags = StallMSH2OnSSH2Start}}, // SD Gundam G Century S (Japan) -- stuck on a black screen at startup
    {"T-30812G",  {.flags = StallMSH2OnSSH2Start}}, // Shutsudou! Miniskirt Police (Japan) -- stuck on a black screen at startup
    {"T-26413G",  {.flags = StallMSH2OnSSH2Start}}, // Super Tempo (Japan) -- black screen after the SEGA logo
    {"T-17703G",  {.flags = StallMSH2OnSSH2Start}}, // Tennis Arena (Japan) -- stuck on a black screen at startup
    {"T-32508G",  {.flags = StallMSH2OnSSH2Start}}, // Tilk - Aoi Umi kara Kita Shoujo (Japan) -- stuck on a black screen at startup
    {"T-27804G",  {.flags = StallMSH2OnSSH2Start}}, // Yuukyuu Gensoukyoku (Japan) -- stuck on a black screen at startup
    {"T-27807G",  {.flags = StallMSH2OnSSH2Start}}, // Yuukyuu Gensoukyoku 2nd Album (Japan) -- stuck on a black screen at startup
    {"6106602",   {.flags = StallMSH2OnSSH2Start}}, // Yuukyuu Gensoukyoku (Japan) (Demo) -- stuck on a black screen at startup
    {"T-27808G",  {.flags = StallMSH2OnSSH2Start}}, // Yuukyuu Gensoukyoku Ensemble (Japan) -- stuck on a black screen at startup
    {"T-27809G",  {.flags = StallMSH2OnSSH2Start}}, // Yuukyuu Gensoukyoku Ensemble 2 (Japan) -- stuck on a black screen at startup
    {"T-27806G",  {.flags = StallMSH2OnSSH2Start}}, // Yuukyuu no Kobako Official Collection (Japan) -- stuck on a black screen at startup
    {"T-21401G",  {.flags = StallMSH2OnSSH2Start}}, // Zero4 Champ DooZy-J Type-R (Japan) -- stuck on a black screen at startup
};

static const std::unordered_map<XXH128Hash, GameInfo> kGameInfosByHash = {
    {MakeXXH128Hash(0xCFA7E24F43C986F7, 0x051DAF831876C5FD), {.flags = Cart_DRAM48Mbit}}, // Heart of Darkness (Japan) (Prototype)
    {MakeXXH128Hash(0x1CA5BBEEDDE26CFB, 0x35022396BBABB48A), {.flags = Cart_DRAM8Mbit}},  // Real Bout Garou Densetsu Demo (Japan)
};
// clang-format on

const GameInfo *GetGameInfo(std::string_view productCode, XXH128Hash hash) {
    if (kGameInfosByCode.contains(productCode)) {
        return &kGameInfosByCode.at(productCode);
    } else if (kGameInfosByHash.contains(hash)) {
        return &kGameInfosByHash.at(hash);
    } else {
        return nullptr;
    }
}

} // namespace ymir::db
