/*
* This file is part of the Legends of Azeroth Pandaria Project. See THANKS file for Copyright information
*
* This program is free software; you can redistribute it and/or modify it
* under the terms of the GNU General Public License as published by the
* Free Software Foundation; either version 2 of the License, or (at your
* option) any later version.
*
* This program is distributed in the hope that it will be useful, but WITHOUT
    10|* ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
* FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
* more details.
*
* You should have received a copy of the GNU General Public License along
* with this program. If not, see <http://www.gnu.org/licenses/>.
*/

#ifndef _PLAYER_H
#define _PLAYER_H
    20|
#include "DBCStores.h"
#include "GroupReference.h"
#include "MapReference.h"

#include "Item.h"
#include "PetDefines.h"
#include "PhaseMgr.h"
#include "PlayerTaxi.h"
#include "QuestDef.h"
#include "SpellMgr.h"
#include "Unit.h"
#include "Opcodes.h"
#include "WorldSession.h"
#include "ObjectMgr.h"
#include "SceneMgr.h"
#include "VignetteMgr.h"

#include <memory>
#include <string>
#include <vector>
#include <boost/dynamic_bitset.hpp>

struct AuctionQueryContext;
struct CreatureTemplate;
struct Mail;
struct ItemExtendedCostEntry;
struct TrainerSpell;
struct VendorItem;

class BattlePetMgr;
class CinematicMgr;
class Channel;
class CharacterCreateInfo;
class Creature;
class DynamicObject;
class Group;
class Guild;
class LootLockoutMap;
class OutdoorPvP;
class Pet;
class PhaseMgr;
class PlayerMenu;
class PlayerSocial;
class PlayerAchievementMgr;
class ReputationMgr;
class SpellCastTargets;
class UpdateMask;
class PlayerAI;
class SpellHistory;
class TradeData;

typedef std::deque<Mail*> PlayerMails;

#define PLAYER_MAX_SKILLS           128
enum SkillFieldOffset
{
    SKILL_ID_OFFSET = 0,
    SKILL_STEP_OFFSET = 64,
    SKILL_RANK_OFFSET = SKILL_STEP_OFFSET + 64,
    SUBSKILL_START_RANK_OFFSET = SKILL_RANK_OFFSET + 64,
    SKILL_MAX_RANK_OFFSET = SUBSKILL_START_RANK_OFFSET + 64,
    SKILL_MODIFIER_OFFSET = SKILL_MAX_RANK_OFFSET + 64,
    SKILL_TALENT_OFFSET = SKILL_MODIFIER_OFFSET + 64
};

#define PLAYER_MAX_DAILY_QUESTS     750
#define PLAYER_EXPLORED_ZONES_SIZE  200

struct ActionButtonPACKET
{
    uint32 id;
    uint32 type;
};

// Note: SPELLMOD_* values is aura types in fact
enum SpellModType
{
    SPELLMOD_FLAT = 107,                            // SPELL_AURA_ADD_FLAT_MODIFIER
    SPELLMOD_PCT = 108                             // SPELL_AURA_ADD_PCT_MODIFIER
};

// 2^n values, Player::m_isunderwater is a bitmask. These are Trinity internal values, they are never send to any client
enum PlayerUnderwaterState
{
    UNDERWATER_NONE = 0x00,
    UNDERWATER_INWATER = 0x01,             // terrain type is water and player is afflicted by it
    UNDERWATER_INLAVA = 0x02,             // terrain type is lava and player is afflicted by it
    UNDERWATER_INSLIME = 0x04,             // terrain type is lava and player is afflicted by it
    UNDERWATER_INDARKWATER = 0x08,             // terrain type is dark water and player is afflicted by it

    UNDERWATER_EXIST_TIMERS = 0x10
};

enum BuyBankSlotResult
{
    ERR_BANKSLOT_FAILED_TOO_MANY = 0,
    ERR_BANKSLOT_INSUFFICIENT_FUNDS = 1,
    ERR_BANKSLOT_NOTBANKER = 2,
    ERR_BANKSLOT_OK = 3
};

enum AttackSwingResult : int32
{
    ATTACKSWING_DONT_REPORT   = -1, // Don't send to client in HandleAttackSwingOpcode
    ATTACKSWING_NOT_IN_RANGE  = 0,
    ATTACKSWING_BAD_FACING    = 1,
    ATTACKSWING_DEAD_TARGET   = 2,
    ATTACKSWING_CANNOT_ATTACK = 3
};

enum PlayerSpellState
{
    PLAYERSPELL_UNCHANGED = 0,
    PLAYERSPELL_CHANGED = 1,
    PLAYERSPELL_NEW = 2,
    PLAYERSPELL_REMOVED = 3,
    PLAYERSPELL_TEMPORARY = 4
};

struct PlayerSpell
{
    PlayerSpellState state : 8;
    bool active : 1;                             // show in spellbook
    bool dependent : 1;                             // learned as result another spell learn, skill grow, quest reward, etc
    bool disabled : 1;                             // first rank has been learned in result talent learn but currently talent unlearned, save max learned ranks
};

struct PlayerTalent
{
    PlayerSpellState state : 8;
    uint8 spec : 8;
};

extern uint32 const MasterySpells [MAX_CLASSES];

enum TalentTree // talent tabs
{
    TALENT_TREE_WARRIOR_ARMS = 746,
    TALENT_TREE_WARRIOR_FURY = 815,
    TALENT_TREE_WARRIOR_PROTECTION = 845,
    TALENT_TREE_PALADIN_HOLY = 831,
    TALENT_TREE_PALADIN_PROTECTION = 839,
    TALENT_TREE_PALADIN_RETRIBUTION = 855,
    TALENT_TREE_HUNTER_BEAST_MASTERY = 811,
    TALENT_TREE_HUNTER_MARKSMANSHIP = 807,
    TALENT_TREE_HUNTER_SURVIVAL = 809,
    TALENT_TREE_ROGUE_ASSASSINATION = 182,
    TALENT_TREE_ROGUE_COMBAT = 181,
    TALENT_TREE_ROGUE_SUBTLETY = 183,
    TALENT_TREE_PRIEST_DISCIPLINE = 760,
    TALENT_TREE_PRIEST_HOLY = 813,
    TALENT_TREE_PRIEST_SHADOW = 795,
    TALENT_TREE_DEATH_KNIGHT_BLOOD = 398,
    TALENT_TREE_DEATH_KNIGHT_FROST = 399,
    TALENT_TREE_DEATH_KNIGHT_UNHOLY = 400,
    TALENT_TREE_SHAMAN_ELEMENTAL = 261,
    TALENT_TREE_SHAMAN_ENHANCEMENT = 263,
    TALENT_TREE_SHAMAN_RESTORATION = 262,
    TALENT_TREE_MAGE_ARCANE = 799,
    TALENT_TREE_MAGE_FIRE = 851,
    TALENT_TREE_MAGE_FROST = 823,
    TALENT_TREE_WARLOCK_AFFLICTION = 871,
    TALENT_TREE_WARLOCK_DEMONOLOGY = 867,
    TALENT_TREE_WARLOCK_DESTRUCTION = 865,
    TALENT_TREE_DRUID_BALANCE = 752,
    TALENT_TREE_DRUID_FERAL_COMBAT = 750,
    TALENT_TREE_DRUID_RESTORATION = 748,
    TALENT_TREE_MONK_BREWMASTER = 268,
    TALENT_TREE_MONK_MISTWEAVER = 270,
    TALENT_TREE_MONK_WINDWALKER = 269
};

enum class SpellModDropPhase : int32
{
    OnSpellFinish,
    OnCast,
};

// Spell modifier (used for modify other spells)
struct SpellModifier
{
    SpellModifier(Aura* aura = nullptr, AuraEffect* eff = nullptr)
        : ownerAura(aura), effect(eff) { }

    SpellModOp   op = SPELLMOD_DAMAGE;
    SpellModType type = SPELLMOD_FLAT;
    int16 charges = 0;
    float value = 0.0f;
    flag128 mask;
    uint32 spellId = 0;
    Aura* const ownerAura;
    AuraEffect* const effect;
    SpellModDropPhase dropPhase = SpellModDropPhase::OnSpellFinish;
};

enum PlayerCurrencyState
{
    PLAYERCURRENCY_UNCHANGED = 0,
    PLAYERCURRENCY_CHANGED = 1,
    PLAYERCURRENCY_NEW = 2,
    PLAYERCURRENCY_REMOVED = 3     //not removed just set count == 0
};

struct PlayerCurrency
{
    PlayerCurrencyState state;
    uint32 totalCount;
    uint32 weekCount;
    uint32 seasonCount;
    uint8 flags;
};

typedef std::unordered_map<uint32, PlayerTalent*> PlayerTalentMap;
typedef std::unordered_map<uint32, PlayerSpell*> PlayerSpellMap;
typedef std::list<SpellModifier*> SpellModList;
typedef std::unordered_map<uint32, PlayerCurrency> PlayerCurrenciesMap;

typedef std::list<uint64> WhisperListContainer;

/// Maximum number of CompactUnitFrames profiles
#define MAX_CUF_PROFILES 5

/// Bit index used in the many bool options of CompactUnitFrames
enum CUFBoolOptions
{
    CUF_KEEP_GROUPS_TOGETHER,
    CUF_DISPLAY_PETS,
    CUF_DISPLAY_MAIN_TANK_AND_ASSIST,
    CUF_DISPLAY_HEAL_PREDICTION,
    CUF_DISPLAY_AGGRO_HIGHLIGHT,
    CUF_DISPLAY_ONLY_DISPELLABLE_DEBUFFS,
    CUF_DISPLAY_POWER_BAR,
    CUF_DISPLAY_BORDER,
    CUF_USE_CLASS_COLORS,
    CUF_DISPLAY_NON_BOSS_DEBUFFS,
    CUF_DISPLAY_HORIZONTAL_GROUPS,
    CUF_LOCKED,
    CUF_SHOWN,
    CUF_AUTO_ACTIVATE_2_PLAYERS,
    CUF_AUTO_ACTIVATE_3_PLAYERS,
    CUF_AUTO_ACTIVATE_5_PLAYERS,
    CUF_AUTO_ACTIVATE_10_PLAYERS,
    CUF_AUTO_ACTIVATE_15_PLAYERS,
    CUF_AUTO_ACTIVATE_25_PLAYERS,
    CUF_AUTO_ACTIVATE_40_PLAYERS,
    CUF_AUTO_ACTIVATE_SPEC_1,
    CUF_AUTO_ACTIVATE_SPEC_2,
    CUF_AUTO_ACTIVATE_PVP,
    CUF_AUTO_ACTIVATE_PVE,
    CUF_UNK_145,
    CUF_UNK_156,
    CUF_UNK_157,

    // The unks is _LOCKED and _SHOWN and _DYNAMIC, unknown order

    CUF_BOOL_OPTIONS_COUNT,
};

/// Represents a CompactUnitFrame profile
struct CUFProfile
{
    CUFProfile() : ProfileName(), BoolOptions() // might want to change default value for options
    {
        FrameHeight = 0;
        FrameWidth = 0;
        SortBy = 0;
        HealthText = 0;
        Unk146 = 0;
        Unk147 = 0;
        Unk148 = 0;
        Unk150 = 0;
        Unk152 = 0;
        Unk154 = 0;
    }

    CUFProfile(const std::string& name, uint16 frameHeight, uint16 frameWidth, uint8 sortBy, uint8 healthText, uint32 boolOptions,
               uint8 unk146, uint8 unk147, uint8 unk148, uint16 unk150, uint16 unk152, uint16 unk154)
               : ProfileName(name), BoolOptions((int) boolOptions)
    {
        FrameHeight = frameHeight;
        FrameWidth = frameWidth;
        SortBy = sortBy;
        HealthText = healthText;
        Unk146 = unk146;
        Unk147 = unk147;
        Unk148 = unk148;
        Unk150 = unk150;
        Unk152 = unk152;
        Unk154 = unk154;
    }

    std::string ProfileName;
    uint16 FrameHeight;
    uint16 FrameWidth;
    uint8 SortBy;
    uint8 HealthText;

    // LeftAlign, TopAlight, BottomAllign (unk order)
    uint8 Unk146;
    uint8 Unk147;
    uint8 Unk148;

    // LeftOffset, TopOffset and BottomOffset (unk order)
    uint16 Unk150;
    uint16 Unk152;
    uint16 Unk154;

    std::bitset<CUF_BOOL_OPTIONS_COUNT> BoolOptions;

    // More fields can be added to BoolOptions without changing DB schema (up to 32, currently 27)
};

struct SpellCooldown
{
    TimeValue end;
    uint32 itemid;
};

typedef std::map<uint32, SpellCooldown> SpellCooldowns;
typedef std::list<uint32> SpellCooldownToRemove;
typedef std::unordered_map<uint32 /*instanceId*/, time_t/*releaseTime*/> InstanceTimeMap;

enum TrainerSpellState
{
    TRAINER_SPELL_GRAY = 0,
    TRAINER_SPELL_GREEN = 1,
    TRAINER_SPELL_RED = 2,
    TRAINER_SPELL_GREEN_DISABLED = 10                       // custom value, not send to client: formally green but learn not allowed
};

enum ActionButtonUpdateState
{
    ACTIONBUTTON_UNCHANGED = 0,
    ACTIONBUTTON_CHANGED = 1,
    ACTIONBUTTON_NEW = 2,
    ACTIONBUTTON_DELETED = 3
};

enum ActionButtonType
{
    ACTION_BUTTON_SPELL = 0x00,
    ACTION_BUTTON_C = 0x01,                         // click?
    ACTION_BUTTON_EQSET = 0x20,
    ACTION_BUTTON_DROPDOWN = 0x30,
    ACTION_BUTTON_MACRO = 0x40,
    ACTION_BUTTON_CMACRO = ACTION_BUTTON_C | ACTION_BUTTON_MACRO,
    ACTION_BUTTON_ITEM = 0x80
};

enum ReputationSource
{
    REPUTATION_SOURCE_KILL,
    REPUTATION_SOURCE_QUEST,
    REPUTATION_SOURCE_DAILY_QUEST,
    REPUTATION_SOURCE_WEEKLY_QUEST,
    REPUTATION_SOURCE_MONTHLY_QUEST,
    REPUTATION_SOURCE_REPEATABLE_QUEST,
    REPUTATION_SOURCE_SPELL
};

#define ACTION_BUTTON_ACTION(X) (uint32(X) & 0x00FFFFFF)
#define ACTION_BUTTON_TYPE(X)   ((uint32(X) & 0xFF000000) >> 24)
#define MAX_ACTION_BUTTON_ACTION_VALUE (0x00FFFFFF+1)

struct ActionButton
{
    ActionButton() : packedData(0), uState(ACTIONBUTTON_NEW)
    { }

    uint32 packedData;
    ActionButtonUpdateState uState;

    // helpers
    ActionButtonType GetType() const
    {
        return ActionButtonType(ACTION_BUTTON_TYPE(packedData));
    }
    uint32 GetAction() const
    {
        return ACTION_BUTTON_ACTION(packedData);
    }
    void SetActionAndType(uint32 action, ActionButtonType type)
    {
        uint32 newData = action | (uint32(type) << 24);
        if (newData != packedData || uState == ACTIONBUTTON_DELETED)
        {
            packedData = newData;
            if (uState != ACTIONBUTTON_NEW)
                uState = ACTIONBUTTON_CHANGED;
        }
    }
};

#define  MAX_ACTION_BUTTONS 132                             //checked in 3.2.0

typedef std::map<uint8, ActionButton> ActionButtonList;

struct PvPInfo
{
    bool IsHostile = false;
    bool IsInHostileArea = false;       // Marks if player is in an area which forces PvP flag
    bool IsInNoPvPArea = false;         // Marks if player is in a sanctuary or friendly capital city
    bool IsInFFAPvPArea = false;        // Marks if player is in an FFAPvP area (such as Gurubashi Arena)
    TimeValue OffTime;                  // Time when pvp timer will disappear on the client
    TimeValue LastPvPTime;              // Time when the player had last pvp action
};

struct DuelInfo
{
    DuelInfo() : initiator(NULL), opponent(NULL), startTimer(0), startTime(0), outOfBound(0), isMounted(false)
    { }

    Player* initiator;
    Player* opponent;
    time_t startTimer;
    time_t startTime;
    time_t outOfBound;
    bool isMounted;
};

struct Areas
{
    uint32 areaID;
    uint32 areaFlag;
    float x1;
    float x2;
    float y1;
    float y2;
};

#define MAX_RUNES       6

enum RuneReadiness
{
    RUNE_READINESS_FULL = 10000,
    RUNE_READINESS_MISS = RUNE_READINESS_FULL - 1500     // cooldown applied on runes when the spell misses
};

enum RuneType
{
    RUNE_BLOOD = 0,
    RUNE_UNHOLY = 1,
    RUNE_FROST = 2,
    RUNE_DEATH = 3,
    NUM_RUNE_TYPES = 4
};

enum class RuneState
{
    Ready,
    PenaltyCooldown,
    NormalCooldown,
    FullyDepleted
};

struct RuneInfo
{
    uint8 BaseRune = 0;
    uint8 CurrentRune = 0;
    uint32 Readiness = RUNE_READINESS_FULL;
    RuneState State = RuneState::Ready;
    uint32 SpellId = 0;
    bool Permanently = false;
};

struct Runes
{
    RuneInfo runes [MAX_RUNES];
    uint8 runeState;                                        // mask of available runes
    uint8 lastUsedRuneMask;

    void SetRuneState(uint8 index, bool set = true)
    {
        if (set)
            runeState |= (1 << index);                      // usable
        else
            runeState &= ~(1 << index);                     // on cooldown
    }
};

struct EnchantDuration
{
    EnchantDuration() : item(NULL), slot(MAX_ENCHANTMENT_SLOT), leftduration(0)
    { };
    EnchantDuration(Item* _item, EnchantmentSlot _slot, uint32 _leftduration) : item(_item), slot(_slot),
        leftduration(_leftduration)
    {
        ASSERT(item);
    };

    Item* item;
    EnchantmentSlot slot;
    uint32 leftduration;
};

typedef std::list<EnchantDuration> EnchantDurationList;
typedef std::list<Item*> ItemDurationList;

enum DrunkenState
{
    DRUNKEN_SOBER = 0,
    DRUNKEN_TIPSY = 1,
    DRUNKEN_DRUNK = 2,
    DRUNKEN_SMASHED = 3
};

#define MAX_DRUNKEN   4

enum PlayerFlags
{
    PLAYER_FLAGS_GROUP_LEADER = 0x00000001,
    PLAYER_FLAGS_AFK = 0x00000002,
    PLAYER_FLAGS_DND = 0x00000004,
    PLAYER_FLAGS_GM = 0x00000008,
    PLAYER_FLAGS_GHOST = 0x00000010,
    PLAYER_FLAGS_RESTING = 0x00000020,
    PLAYER_FLAGS_UNK6 = 0x00000040,
    PLAYER_FLAGS_UNK7 = 0x00000080,       // pre-3.0.3 PLAYER_FLAGS_FFA_PVP flag for FFA PVP state
    PLAYER_FLAGS_CONTESTED_PVP = 0x00000100,       // Player has been involved in a PvP combat and will be attacked by contested guards
    PLAYER_FLAGS_IN_PVP = 0x00000200,
    PLAYER_FLAGS_HIDE_HELM = 0x00000400,
    PLAYER_FLAGS_HIDE_CLOAK = 0x00000800,
    PLAYER_FLAGS_PLAYED_LONG_TIME = 0x00001000,       // played long time
    PLAYER_FLAGS_PLAYED_TOO_LONG = 0x00002000,       // played too long time
    PLAYER_FLAGS_IS_OUT_OF_BOUNDS = 0x00004000,
    PLAYER_FLAGS_DEVELOPER = 0x00008000,       // <Dev> prefix for something?
    PLAYER_FLAGS_UNK16 = 0x00010000,       // pre-3.0.3 PLAYER_FLAGS_SANCTUARY flag for player entered sanctuary
    PLAYER_FLAGS_TAXI_BENCHMARK = 0x00020000,       // taxi benchmark mode (on/off) (2.0.1)
    PLAYER_FLAGS_PVP_TIMER = 0x00040000,       // 3.0.2, pvp timer active (after you disable pvp manually)
    PLAYER_FLAGS_UBER = 0x00080000,
    PLAYER_FLAGS_UNK20 = 0x00100000,
    PLAYER_FLAGS_UNK21 = 0x00200000,
    PLAYER_FLAGS_COMMENTATOR2 = 0x00400000,
    PLAYER_FLAGS_ALLOW_ONLY_ABILITY = 0x00800000,       // used by bladestorm and killing spree, allowed only spells with SPELL_ATTR0_REQ_AMMO, SPELL_EFFECT_ATTACK, checked only for active player
    PLAYER_FLAGS_BATTLE_PET_ENABLED = 0x01000000,
    PLAYER_FLAGS_NO_XP_GAIN = 0x02000000,
    PLAYER_FLAGS_UNK26 = 0x04000000,
    PLAYER_FLAGS_AUTO_DECLINE_GUILD = 0x08000000,       // Automatically declines guild invites
    PLAYER_FLAGS_GUILD_LEVEL_ENABLED = 0x10000000,       // Lua_GetGuildLevelEnabled() - enables guild leveling related UI
    PLAYER_FLAGS_VOID_UNLOCKED = 0x20000000,       // void storage
    PLAYER_FLAGS_UNK30 = 0x40000000,
    PLAYER_FLAGS_UNK31 = 0x80000000
};

#define KNOWN_TITLES_SIZE   4
#define MAX_TITLE_INDEX     (KNOWN_TITLES_SIZE * 64)        // 4 uint64 fields

// used in PLAYER_FIELD_BYTES values
enum PlayerFieldByteFlags
{
    PLAYER_FIELD_BYTE_TRACK_STEALTHED = 0x00000002,
    PLAYER_FIELD_BYTE_RELEASE_TIMER = 0x00000008,       // Display time till auto release spirit
    PLAYER_FIELD_BYTE_NO_RELEASE_WINDOW = 0x00000010        // Display no "release spirit" window at all
};

// used in UNIT_FIELD_BYTES_2 values
enum PlayerFieldByte2Flags
{
    PLAYER_FIELD_BYTE2_NONE = 0x00,
    PLAYER_FIELD_BYTE2_STEALTH = 0x20,
    PLAYER_FIELD_BYTE2_INVISIBILITY_GLOW = 0x40
};

enum MirrorTimerType
{
    FATIGUE_TIMER = 0,
    BREATH_TIMER = 1,
    FIRE_TIMER = 2 // feign death
};
#define MAX_TIMERS      3
#define DISABLED_MIRROR_TIMER   -1

// 2^n values
enum PlayerExtraFlags
{
    // gm abilities
    PLAYER_EXTRA_GM_ON = 0x0001,
    PLAYER_EXTRA_ACCEPT_WHISPERS = 0x0004,
    PLAYER_EXTRA_TAXICHEAT = 0x0008,
    PLAYER_EXTRA_GM_INVISIBLE = 0x0010,
    PLAYER_EXTRA_GM_CHAT = 0x0020,               // Show GM badge in chat messages

    // other states
    PLAYER_EXTRA_PVP_DEATH = 0x0100                // store PvP death status until corpse creating.
};

// 2^n values
enum AtLoginFlags
{
    AT_LOGIN_NONE               = 0x00,
    AT_LOGIN_RENAME             = 0x01,
    AT_LOGIN_RESET_SPELLS       = 0x02,
    AT_LOGIN_RESET_TALENTS      = 0x04,
    AT_LOGIN_CUSTOMIZE          = 0x08,
    AT_LOGIN_RESET_PET_TALENTS  = 0x10,
    AT_LOGIN_FIRST              = 0x20,
    AT_LOGIN_CHANGE_FACTION     = 0x40,
    AT_LOGIN_CHANGE_RACE        = 0x80,
    AT_LOGIN_LEARN_CLASS_SPELLS = 0x100,
    AT_LOGIN_POST_AUTOTRANSFER  = 0x200,
    AT_LOGIN_RESURRECT          = 0x400,
};

typedef std::map<uint32, QuestStatusData> QuestStatusMap;
typedef std::map<uint32, uint32> QuestObjectiveStatusMap;
typedef std::set<uint32> RewardedQuestSet;

//               quest,  keep
typedef std::map<uint32, bool> QuestStatusSaveMap;

// Size (in bytes) of client completed quests bit map
#define QUESTS_COMPLETED_BITS_SIZE 2048

enum QuestSlotOffsets
{
    QUEST_ID_OFFSET = 0,
    QUEST_STATE_OFFSET = 1,
    QUEST_COUNTS_OFFSET = 2,
    QUEST_TIME_OFFSET = 14
};

#define MAX_QUEST_COUNTS 24
#define MAX_QUEST_OFFSET 15

enum QuestSlotStateMask
{
    QUEST_STATE_NONE = 0x0000,
    QUEST_STATE_COMPLETE = 0x0001,
    QUEST_STATE_FAIL = 0x0002
};

enum SkillUpdateState
{
    SKILL_UNCHANGED = 0,
    SKILL_CHANGED = 1,
    SKILL_NEW = 2,
    SKILL_DELETED = 3
};

struct SkillStatusData
{
    SkillStatusData(uint8 _pos, SkillUpdateState _uState) : pos(_pos), uState(_uState)
    { }
    uint8 pos;
    SkillUpdateState uState;
};

typedef std::unordered_map<uint32, SkillStatusData> SkillStatusMap;

class Quest;
class Spell;
class Item;
class WorldSession;

enum PlayerSlots
{
    // first slot for item stored (in any way in player m_items data)
    PLAYER_SLOT_START = 0,
    // last+1 slot for item stored (in any way in player m_items data)
    PLAYER_SLOT_END = 86,
    PLAYER_SLOTS_COUNT = (PLAYER_SLOT_END - PLAYER_SLOT_START)
};

#define INVENTORY_SLOT_BAG_0    255

enum EquipmentSlots                                         // 19 slots
{
    EQUIPMENT_SLOT_START = 0,
    EQUIPMENT_SLOT_HEAD = 0,
    EQUIPMENT_SLOT_NECK = 1,
    EQUIPMENT_SLOT_SHOULDERS = 2,
    EQUIPMENT_SLOT_BODY = 3,
    EQUIPMENT_SLOT_CHEST = 4,
    EQUIPMENT_SLOT_WAIST = 5,
    EQUIPMENT_SLOT_LEGS = 6,
    EQUIPMENT_SLOT_FEET = 7,
    EQUIPMENT_SLOT_WRISTS = 8,
    EQUIPMENT_SLOT_HANDS = 9,
    EQUIPMENT_SLOT_FINGER1 = 10,
    EQUIPMENT_SLOT_FINGER2 = 11,
    EQUIPMENT_SLOT_TRINKET1 = 12,
    EQUIPMENT_SLOT_TRINKET2 = 13,
    EQUIPMENT_SLOT_BACK = 14,
    EQUIPMENT_SLOT_MAINHAND = 15,
    EQUIPMENT_SLOT_OFFHAND = 16,
    EQUIPMENT_SLOT_RANGED  = 17,
    EQUIPMENT_SLOT_TABARD = 18,
    EQUIPMENT_SLOT_END = 19
};

enum InventorySlots                                         // 4 slots
{
    INVENTORY_SLOT_BAG_START = 19,
    INVENTORY_SLOT_BAG_END = 23
};

enum InventoryPackSlots                                     // 16 slots
{
    INVENTORY_SLOT_ITEM_START = 23,
    INVENTORY_SLOT_ITEM_END = 39
};

enum BankItemSlots                                          // 28 slots
{
    BANK_SLOT_ITEM_START = 39,
    BANK_SLOT_ITEM_END = 67
};

enum BankBagSlots                                           // 7 slots
{
    BANK_SLOT_BAG_START = 67,
    BANK_SLOT_BAG_END = 74
};

enum BuyBackSlots                                           // 12 slots
{
    // stored in m_buybackitems
    BUYBACK_SLOT_START = 74,
    BUYBACK_SLOT_END = 86
};

enum EquipmentSetUpdateState
{
    EQUIPMENT_SET_UNCHANGED = 0,
    EQUIPMENT_SET_CHANGED = 1,
    EQUIPMENT_SET_NEW = 2,
    EQUIPMENT_SET_DELETED = 3
};

struct EquipmentSet
{
    EquipmentSet() : Guid(), IgnoreMask(0), state(EQUIPMENT_SET_NEW)
    {
        for (uint8 i = 0; i < EQUIPMENT_SLOT_END; ++i)
            Items [i] = 0;
    }

    uint64 Guid;
    std::string Name;
    std::string IconName;
    uint32 IgnoreMask;
    uint32 Items [EQUIPMENT_SLOT_END];
    EquipmentSetUpdateState state;
};

#define MAX_EQUIPMENT_SET_INDEX 10                          // client limit

typedef std::map<uint32, EquipmentSet> EquipmentSets;

struct ItemPosCount
{
    ItemPosCount(uint16 _pos, uint32 _count) : pos(_pos), count(_count)
    { }
    bool isContainedIn(std::vector<ItemPosCount> const& vec) const;
    uint16 pos;
    uint32 count;
};
typedef std::vector<ItemPosCount> ItemPosCountVec;

enum TransferAbortReason
{
    TRANSFER_ABORT_NOT_FOUND                     = 0x0,  // Transfer Aborted: instance not found
    TRANSFER_ABORT_TOO_MANY_INSTANCES            = 0x4,  // You have entered too many instances recently.
    TRANSFER_ABORT_ERROR                         = 0x5,  //
    TRANSFER_ABORT_ALREADY_COMPLETED_ENCOUNTER   = 0x6,  // You are ineligible to participate in at least one encounter in this instance because you are already locked to an instance in which it has been defeated.
    TRANSFER_ABORT_NOT_FOUND_2                   = 0xA,  // Transfer Aborted: instance not found
    TRANSFER_ABORT_NOT_FOUND_3                   = 0xC,  // Transfer Aborted: instance not found
    TRANSFER_ABORT_MAP_NOT_ALLOWED               = 0xD,  // Map cannot be entered at this time.
    TRANSFER_ABORT_UNIQUE_MESSAGE                = 0xE,  // Until you've escaped TLK's grasp, you cannot leave this place!
    TRANSFER_ABORT_NEED_GROUP                    = 0xF,  // Transfer Aborted: you must be in a raid group to enter this instance
    TRANSFER_ABORT_XREALM_ZONE_DOWN              = 0x11, // Transfer Aborted: cross-realm zone is down
    TRANSFER_ABORT_NOT_FOUND_4                   = 0x12, // Transfer Aborted: instance not found
    TRANSFER_ABORT_DIFFICULTY_NOT_FOUND          = 0x13, // client writes to console "Unable to resolve requested difficultyID %u to actual difficulty for map %d"
    TRANSFER_ABORT_DIFFICULTY                    = 0x14, // <Normal, Heroic, Epic> difficulty mode is not available for %s.
    TRANSFER_ABORT_LOCKED_TO_DIFFERENT_INSTANCE  = 0x16, // You are already locked to %s
    TRANSFER_ABORT_MAX_PLAYERS                   = 0x17, // Transfer Aborted: instance is full
    TRANSFER_ABORT_TOO_MANY_REALM_INSTANCES      = 0x18, // Additional instances cannot be launched, please try again later.
    TRANSFER_ABORT_INSUF_EXPAN_LVL               = 0x19, // You must have <TBC, WotLK> expansion installed to access this area.
    TRANSFER_ABORT_SOLO_PLAYER_SWITCH_DIFFICULTY = 0x1C, // This instance is already in progress. You may only switch difficulties from inside the instance.
    TRANSFER_ABORT_ZONE_IN_COMBAT                = 0x1D, // Unable to zone in while an encounter is in progress.
    TRANSFER_ABORT_REALM_ONLY                    = 0x1F, // All players in the party must be from the same realm to enter %s.
};

enum InstanceResetWarningType
{
    RAID_INSTANCE_WARNING_HOURS = 1,                    // WARNING! %s is scheduled to reset in %d hour(s).
    RAID_INSTANCE_WARNING_MIN = 2,                    // WARNING! %s is scheduled to reset in %d minute(s)!
    RAID_INSTANCE_WARNING_MIN_SOON = 3,                    // WARNING! %s is scheduled to reset in %d minute(s). Please exit the zone or you will be returned to your bind location!
    RAID_INSTANCE_WELCOME = 4,                    // Welcome to %s. This raid instance is scheduled to reset in %s.
    RAID_INSTANCE_EXPIRED = 5
};

class InstanceSave;

enum RestFlag
{
    REST_FLAG_NONE            = 0,
    REST_FLAG_IN_TAVERN       = 1,
    REST_FLAG_IN_CITY         = 2,
    REST_FLAG_IN_FACTION_AREA = 4
};

enum TeleportToOptions
{
    TELE_TO_GM_MODE = 0x01,
    TELE_TO_NOT_LEAVE_TRANSPORT = 0x02,
    TELE_TO_NOT_LEAVE_COMBAT = 0x04,
    TELE_TO_NOT_UNSUMMON_PET = 0x08,
    TELE_TO_SPELL = 0x10,
    TELE_TO_TRANSPORT_TELEPORT = 0x20,
    // issue #101: keep the taxi/flight state across a teleport. Used by the cross-map taxi hop in
    // TaxiHandler (and by the bot module's copy of it). Without it the flight generator was left
    // dangling after the map change, which is what made a gryphon appear in mid-air and fall, and
    // eventually crashed the worldserver.
    TELE_TO_NOT_LEAVE_TAXI = 0x40
};

/// Type of environmental damages
enum EnviromentalDamage
{
    DAMAGE_EXHAUSTED = 0,
    DAMAGE_DROWNING = 1,
    DAMAGE_FALL = 2,
    DAMAGE_LAVA = 3,
    DAMAGE_SLIME = 4,
    DAMAGE_FIRE = 5,
    DAMAGE_FALL_TO_VOID = 6                                 // custom case for fall without durability loss
};

enum PlayerChatTag
{
    CHAT_TAG_NONE = 0x00,
    CHAT_TAG_AFK = 0x01,
    CHAT_TAG_DND = 0x02,
    CHAT_TAG_GM = 0x04,
    CHAT_TAG_COM = 0x08, // Commentator
    CHAT_TAG_DEV = 0x10
};

enum PlayedTimeIndex
{
    PLAYED_TIME_TOTAL = 0,
    PLAYED_TIME_LEVEL = 1
};

#define MAX_PLAYED_TIME_INDEX 2

// used at player loading query list preparing, and later result selection
enum PlayerLoginQueryIndex
{
    PLAYER_LOGIN_QUERY_LOAD_FROM,
    PLAYER_LOGIN_QUERY_LOAD_BOUND_INSTANCES,
    PLAYER_LOGIN_QUERY_LOAD_AURAS,
    PLAYER_LOGIN_QUERY_LOAD_SPELLS,
    PLAYER_LOGIN_QUERY_LOAD_QUEST_STATUS,
    PLAYER_LOGIN_QUERY_LOAD_DAILY_QUEST_STATUS,
    PLAYER_LOGIN_QUERY_LOAD_REPUTATION,
    PLAYER_LOGIN_QUERY_LOAD_INVENTORY,
    PLAYER_LOGIN_QUERY_LOAD_ACTIONS,
    PLAYER_LOGIN_QUERY_LOAD_MAIL_COUNT,
    PLAYER_LOGIN_QUERY_LOAD_MAIL_DATE,
    PLAYER_LOGIN_QUERY_LOAD_SOCIAL_LIST,
    PLAYER_LOGIN_QUERY_LOAD_HOME_BIND,
    PLAYER_LOGIN_QUERY_LOAD_SPELL_COOLDOWNS,
    PLAYER_LOGIN_QUERY_LOAD_SPELL_CHARGES,
    PLAYER_LOGIN_QUERY_LOAD_DECLINED_NAMES,
    PLAYER_LOGIN_QUERY_LOAD_GUILD,
    PLAYER_LOGIN_QUERY_LOAD_ACHIEVEMENTS,
    PLAYER_LOGIN_QUERY_LOAD_CRITERIA_PROGRESS,
    PLAYER_LOGIN_QUERY_LOAD_EQUIPMENT_SETS,
    PLAYER_LOGIN_QUERY_LOAD_BG_DATA,
    PLAYER_LOGIN_QUERY_LOAD_GLYPHS,
    PLAYER_LOGIN_QUERY_LOAD_TALENTS,
    PLAYER_LOGIN_QUERY_LOAD_ACCOUNT_DATA,
    PLAYER_LOGIN_QUERY_LOAD_SKILLS,
    PLAYER_LOGIN_QUERY_LOAD_WEEKLY_QUEST_STATUS,
    PLAYER_LOGIN_QUERY_LOAD_RANDOM_BG,
    PLAYER_LOGIN_QUERY_LOAD_WEEKEND_BG,
    PLAYER_LOGIN_QUERY_LOAD_BANNED,
    PLAYER_LOGIN_QUERY_LOAD_QUEST_STATUS_REW,
    PLAYER_LOGIN_QUERY_LOAD_INSTANCE_LOCK_TIMES,
    PLAYER_LOGIN_QUERY_LOAD_SEASONAL_QUEST_STATUS,
    PLAYER_LOGIN_QUERY_LOAD_MONTHLY_QUEST_STATUS,
    PLAYER_LOGIN_QUERY_LOAD_VOID_STORAGE,
    PLAYER_LOGIN_QUERY_LOAD_CURRENCY,
    PLAYER_LOGIN_QUERY_LOAD_CUF_PROFILES,
    PLAYER_LOGIN_QUERY_LOAD_BATTLE_PETS,
    PLAYER_LOGIN_QUERY_LOAD_BATTLE_PET_SLOTS,
    PLAYER_LOGIN_QUERY_LOAD_QUEST_OBJECTIVE_STATUS,
    PLAYER_LOGIN_QUERY_LOAD_CURRENT_PET_ID,
    PLAYER_LOGIN_QUERY_LOAD_AURA_EFFECT,
    PLAYER_LOGIN_QUERY_LOAD_RESEARCH_DIGSITES,
    PLAYER_LOGIN_QUERY_LOAD_RESEARCH_HISTORY,
    PLAYER_LOGIN_QUERY_LOAD_RESEARCH_PROJECTS,
    PLAYER_LOGIN_QUERY_LOOTLOCKOUTS,
    PLAYER_LOGIN_QUERY_LOAD_SERVICES,
    PLAYER_LOGIN_QUERY_LOAD_COMPLETED_CHALLENGES,
    PLAYER_LOGIN_QUERY_LOAD_BONUS_ROLL,
    PLAYER_LOGIN_QUERY_LOAD_DESERTER_INFO,
    PLAYER_LOGIN_QUERY_LOAD_BATTLGEROUND_STATS,
    PLAYER_LOGIN_QUERY_LOAD_CORPSE_LOCATION,
    MAX_PLAYER_LOGIN_QUERY
};

enum PlayerDelayedOperations
{
    DELAYED_SAVE_PLAYER = 0x01,
    DELAYED_RESURRECT_PLAYER = 0x02,
    DELAYED_SPELL_CAST_DESERTER = 0x04,
    DELAYED_BG_MOUNT_RESTORE = 0x08,                     ///< Flag to restore mount state after teleport from BG
    DELAYED_BG_TAXI_RESTORE = 0x10,                     ///< Flag to restore taxi state after teleport from BG
    DELAYED_BG_GROUP_RESTORE = 0x20,                     ///< Flag to restore group state after teleport from BG
    DELAYED_END
};

// Player summoning auto-decline time (in secs)
#define MAX_PLAYER_SUMMON_DELAY                   (2*MINUTE)
// Maximum money amount : 2^31 - 1
TC_GAME_API extern uint64 const MAX_MONEY_AMOUNT;

struct InstancePlayerBind
{
    InstanceSave* save;
    bool perm;
    /* permanent PlayerInstanceBinds are created in Raid/Heroic instances for players
       that aren't already permanently bound when they are inside when a boss is killed
       or when they enter an instance that the group leader is permanently bound to. */
    InstancePlayerBind() : save(NULL), perm(false)
    { }
};

struct AccessRequirement
{
    uint8  levelMin;
    uint8  levelMax;
    uint32 item;
    uint32 item2;
    uint32 quest_A;
    uint32 quest_H;
    uint32 achievement;
    std::string questFailedText;
};

enum CharDeleteMethod
{
    CHAR_DELETE_REMOVE = 0,                      // Completely remove from the database
    CHAR_DELETE_UNLINK = 1                       // The character gets unlinked from the account,
    // the name gets freed up and appears as deleted ingame
};

enum ReferAFriendError
{
    ERR_REFER_A_FRIEND_NONE = 0x00,
    ERR_REFER_A_FRIEND_NOT_REFERRED_BY = 0x01,
    ERR_REFER_A_FRIEND_TARGET_TOO_HIGH = 0x02,
    ERR_REFER_A_FRIEND_INSUFFICIENT_GRANTABLE_LEVELS = 0x03,
    ERR_REFER_A_FRIEND_TOO_FAR = 0x04,
    ERR_REFER_A_FRIEND_DIFFERENT_FACTION = 0x05,
    ERR_REFER_A_FRIEND_NOT_NOW = 0x06,
    ERR_REFER_A_FRIEND_GRANT_LEVEL_MAX_I = 0x07,
    ERR_REFER_A_FRIEND_NO_TARGET = 0x08,
    ERR_REFER_A_FRIEND_NOT_IN_GROUP = 0x09,
    ERR_REFER_A_FRIEND_SUMMON_LEVEL_MAX_I = 0x0A,
    ERR_REFER_A_FRIEND_SUMMON_COOLDOWN = 0x0B,
    ERR_REFER_A_FRIEND_INSUF_EXPAN_LVL = 0x0C,
    ERR_REFER_A_FRIEND_SUMMON_OFFLINE_S = 0x0D
};

enum PlayerRestState
{
    REST_STATE_RESTED = 0x01,
    REST_STATE_NOT_RAF_LINKED = 0x02,
    REST_STATE_RAF_LINKED = 0x06
};

enum PlayerCommandStates
{
    CHEAT_NONE = 0x00,
    CHEAT_GOD = 0x01,
    CHEAT_CASTTIME = 0x02,
    CHEAT_COOLDOWN = 0x04,
    CHEAT_POWER = 0x08,
    CHEAT_WATERWALK = 0x10
};

enum ToastTypes
{
    TOAST_TYPE_ITEM         = 0,
    TOAST_TYPE_UNK          = 1,
    TOAST_TYPE_CURRENCY     = 2,
    TOAST_TYPE_MONEY        = 3,
};

enum ToastDispalyTypes
{
    TOAST_DISPLAY_TYPE_ITEM     = 1, // one frame below
    TOAST_DISPLAY_TYPE_CURRENCY = 2, // two frames on top "you recived loot" and "currency name"
    TOAST_DISPLAY_TYPE_UNK      = 3, // some items from timeless isle (looks like 1st type)
};

enum TimerTypes
{
    TIMER_PVP,
    TIMER_CHALLENGE,
    TIMER_SCENARIO,
};

struct CompletedChallenge
{
    CompletedChallenge()
    {
        BestTime = 0;
        LastTime = 0;
        BestMedal = 0;
        BestMedalDate = 0;
    }

    uint32 BestTime;
    uint32 LastTime;
    uint32 BestMedal; // 0 - None, 1 - Bronze, 2 - Silver, 3 - Gold
    uint32 BestMedalDate;
};

typedef std::map<uint32 /*MapId*/, CompletedChallenge> CompletedChallengesMap;

class Player;

/// Holder for Battleground data
struct BGData
{
    BGData() : bgInstanceID(0), bgTypeID(BATTLEGROUND_TYPE_NONE), bgAfkReportedCount(0), bgAfkReportedTimer(0),
        bgTeam(0), mountSpell(0)
    {
        bgQueuesJoinedTime.clear(); ClearTaxiPath();
    }

    uint32 bgInstanceID;                    ///< This variable is set to bg->m_InstanceID,
    ///  when player is teleported to BG - (it is battleground's GUID)
    BattlegroundTypeId bgTypeID;

    std::map<uint32, uint32> bgQueuesJoinedTime;

    uint8              bgAfkReportedCount;
    time_t             bgAfkReportedTimer;

    uint32 bgTeam;                          ///< What side the player will be added to

    uint32 mountSpell;
    uint32 taxiPath[2];
    uint32 taxiLastNode = 0;

    WorldLocation joinPos;                  ///< From where player entered BG

    void ClearTaxiPath()
    {
        taxiPath [0] = taxiPath [1] = 0;
        taxiLastNode = 0;
    }
    bool HasTaxiPath() const
    {
        return taxiPath [0] && taxiPath [1];
    }
};

struct VoidStorageItem
{
    VoidStorageItem()
    {
        ItemId = 0;
        ItemEntry = 0;
        CreatorGuid = ObjectGuid::Empty;
        ItemRandomPropertyId = 0;
        ItemSuffixFactor = 0;
        ItemUpgradeId = 0;
    }

    VoidStorageItem(uint64 id, uint32 entry, ObjectGuid creator, uint32 randomPropertyId, uint32 suffixFactor, uint32 upgradeId)
    {
        ItemId = id;
        ItemEntry = entry;
        CreatorGuid = creator;
        ItemRandomPropertyId = randomPropertyId;
        ItemSuffixFactor = suffixFactor;
        ItemUpgradeId = upgradeId;
    }

    uint64 ItemId;
    uint32 ItemEntry;
    ObjectGuid CreatorGuid;
    uint32 ItemRandomPropertyId;
    uint32 ItemSuffixFactor;
    uint32 ItemUpgradeId;
};

struct ResurrectionData
{
    ObjectGuid GUID;
    WorldLocation Location;
    uint32 Health;
    uint32 Mana;
    uint32 Aura;
};

struct PlayerTalentInfo
{
    PlayerTalentInfo() : UsedTalentCount(0), ResetTalentsCost(0), ResetTalentsTime(0),
        ResetSpecializationCost(0), ActiveSpec(0), SpecsCount(1), ResetSpecializationTime(0)
    {
        for (uint8 i = 0; i < MAX_TALENT_SPECS; ++i)
        {
            SpecInfo [i].Talents = new PlayerTalentMap();
            memset(SpecInfo [i].Glyphs, 0, MAX_GLYPH_SLOT_INDEX * sizeof(uint32));
            SpecInfo [i].TalentTree = SPEC_NONE;
        }
    }

    ~PlayerTalentInfo()
    {
        for (uint8 i = 0; i < MAX_TALENT_SPECS; ++i)
        {
            for (PlayerTalentMap::const_iterator itr = SpecInfo [i].Talents->begin(); itr != SpecInfo [i].Talents->end(); ++itr)
                delete itr->second;
            delete SpecInfo [i].Talents;
        }
    }

    struct TalentSpecInfo
    {
        PlayerTalentMap* Talents;
        uint32 Glyphs [MAX_GLYPH_SLOT_INDEX];
        Specializations TalentTree;
    } SpecInfo [MAX_TALENT_SPECS];

    uint32 UsedTalentCount;
    uint32 ResetTalentsCost;
    time_t ResetTalentsTime;
    uint32 ResetSpecializationCost;
    time_t ResetSpecializationTime;
    uint8 ActiveSpec;
    uint8 SpecsCount;

private:
    PlayerTalentInfo(PlayerTalentInfo const&) = delete;
};

#define RESEARCH_CONTINENT_COUNT    5
#define RESEARCH_BRANCH_COUNT       13
#define MAX_DIGSITES_PER_CONTINENT  4
#define MAX_FINDS_PER_DIGSITE       6

const uint32 ResearchContinents [RESEARCH_CONTINENT_COUNT] = { 0, 1, 530, 571, 870 }; // Eastern Kingdoms, Kalimdor, Outland, Northrend, Pandaria

struct ResearchDigsite
{
    ResearchDigsite(ResearchDigsiteInfo const* digsiteInfo, uint8 remainingFindCount) : _digsiteInfo(digsiteInfo), _archaeologyFind(NULL), _remainingFindCount(remainingFindCount)
    { }

    void SelectNewArchaeologyFind(bool onInit);
    void ChangeArchaeologyFind(ArchaeologyFindInfo const* find)
    {
        _archaeologyFind = find;
    }
    ArchaeologyFindInfo const* GetArchaeologyFind()
    {
        return _archaeologyFind;
    }
    bool IsEmptyDigsite()
    {
        return !_remainingFindCount;
    }

    uint32 GetDigsiteId()
    {
        return _digsiteInfo->digsiteId;
    }

    ResearchDigsiteInfo const* GetDigsiteInfo()
    {
        return _digsiteInfo;
    }
    uint8 GetRemainingFindCount()
    {
        return _remainingFindCount;
    }

    private:
    ResearchDigsiteInfo const* _digsiteInfo;
    ArchaeologyFindInfo const* _archaeologyFind;
    uint8 _remainingFindCount;
};

struct ResearchProjectHistory
{
    uint32 researchCount;
    uint32 firstResearchTimestamp;
};

typedef std::unordered_map<uint32 /*projectId*/, ResearchProjectHistory> ResearchHistoryMap;
typedef std::unordered_map<uint32 /*branchId*/, uint32 /*projectId*/> ResearchProjectMap;

struct LastTargetInfo
{
    uint32 Timer = 0;
    uint32 Priority = 0;
};

enum class GroupSlot : uint8
{
    Original,       // LE_PARTY_CATEGORY_HOME       (home i.e. home realm only)
    Instance,       // LE_PARTY_CATEGORY_INSTANCE
    Max,
};

#define SPELL_VALOR_OF_THE_ANCIENTS 130609

enum class LootLockoutType
{
    PersonalLoot        = 0,    // World bosses + Lfr + flex 
    BonusLoot           = 1,    // Per boss per week per difficult. Actually normal/heroic 10/25 must be one, but since we have all 4 difficulties as separate lockouts for normal loot...
    MoguSeals           = 2,    // Per boss per week. First quest for legendary cloak
    SecretOfTheEmpire   = 3,    // Per boss per week. Second quest for legendary cloak
    TitanRunestone      = 4,    // Per boss per week. Third quest for legendary cloak
    HeirloomWeapon      = 5,    // One boss (Garrosh) per week per difficulty
    Max
};

class TC_GAME_API Player : public Unit, public GridObject<Player>
{
    friend class WorldSession;
    friend class CinematicMgr;
    friend void Item::AddToUpdateQueueOf(Player* player);
    friend void Item::RemoveFromUpdateQueueOf(Player* player);
    public:
    explicit Player(WorldSession* session);
    ~Player();

    PlayerAI* AI() const { return reinterpret_cast<PlayerAI*>(i_AI); }

    void CleanupsBeforeDelete(bool finalCleanup = true);

    void AddToWorld();
    void RemoveFromWorld();

    void SetObjectScale(float scale)
    {
        Unit::SetObjectScale(scale);
        SetFloatValue(UNIT_FIELD_BOUNDING_RADIUS, scale * DEFAULT_PLAYER_BOUNDING_RADIUS);
        SetFloatValue(UNIT_FIELD_COMBAT_REACH, scale * DEFAULT_PLAYER_COMBAT_REACH);
    }

    bool TeleportTo(uint32 mapid, float x, float y, float z, float orientation, uint32 options = 0);
    bool TeleportTo(WorldLocation const &loc, uint32 options = 0);
    bool TeleportToBGEntryPoint();

    void SetSummonPoint(uint32 mapid, float x, float y, float z);
    void SummonIfPossible(bool agree);

    bool Create(uint32 guidlow, CharacterCreateInfo* createInfo);

    void Update(uint32 time);

    static bool BuildEnumData(PreparedQueryResult result, ByteBuffer* dataBuffer, ByteBuffer* bitBuffer, bool boosted = false);

    void SetInWater(bool apply);

    bool IsInAreaTrigger(const AreaTriggerEntry* areaTrigger) const;

    void SendInitialPacketsBeforeAddToMap();
    void SendInitialPacketsAfterAddToMap();
    void SendTransferAborted(uint32 mapid, TransferAbortReason reason, uint8 arg = 0);
    void SendInstanceResetWarning(uint32 mapid, Difficulty difficulty, uint32 time);
    void SendGameError(GameError error, uint32 arg1 = 0, uint32 arg2 = 0);
    void SendAreaTriggerDenied(uint32 trigger, bool entered);

    bool CanInteractWithQuestGiver(Object* questGiver);
    Creature* GetNPCIfCanInteractWith(ObjectGuid guid, uint32 npcflagmask);
    Creature* GetNPCIfCanInteractWithFlag2(ObjectGuid guid, uint32 npcflagmask);
    GameObject* GetGameObjectIfCanInteractWith(ObjectGuid guid, GameobjectTypes type) const;

    void ToggleAFK();
    void ToggleDND();
    bool isAFK() const
    {
        return HasFlag(PLAYER_FIELD_PLAYER_FLAGS, PLAYER_FLAGS_AFK);
    }
    bool isDND() const
    {
        return HasFlag(PLAYER_FIELD_PLAYER_FLAGS, PLAYER_FLAGS_DND);
    }
    uint8 GetChatTag() const;
    std::string autoReplyMsg;

    uint32 GetBarberShopCost(uint8 newhairstyle, uint8 newhaircolor, uint8 newfacialhair, BarberShopStyleEntry const* newSkin = NULL);

    PlayerSocial *GetSocial()
    {
        return m_social.get();
    }

    PlayerTaxi m_taxi;
    void InitTaxiNodesForLevel()
    {
        m_taxi.InitTaxiNodesForLevel(GetRace(), GetClass(), GetLevel());
    }
    bool ActivateTaxiPathTo(std::vector<uint32> const& nodes, Creature* npc = NULL, uint32 spellid = 0);
    bool ActivateTaxiPathTo(uint32 taxi_path_id, uint32 spellid = 0);
    void CleanupAfterTaxiFlight();
    void ContinueTaxiFlight();
    // flags
    bool HasPlayerFlag(PlayerFlags flags) const
    {
        return HasFlag(PLAYER_FIELD_PLAYER_FLAGS, flags) != 0;
    }
    void SetPlayerFlag(PlayerFlags flags)
    {
        SetFlag(PLAYER_FIELD_PLAYER_FLAGS, flags);
    }
    void RemovePlayerFlag(PlayerFlags flags)
    {
        RemoveFlag(PLAYER_FIELD_PLAYER_FLAGS, flags);
    }
    void ReplaceAllPlayerFlags(PlayerFlags flags)
    {
        SetUInt32Value(PLAYER_FIELD_PLAYER_FLAGS, flags);
    }
    // mount_id can be used in scripting calls
    bool isAcceptWhispers() const
    {
        return m_ExtraFlags & PLAYER_EXTRA_ACCEPT_WHISPERS;
    }
    void SetAcceptWhispers(bool on)
    {
        if (on) m_ExtraFlags |= PLAYER_EXTRA_ACCEPT_WHISPERS; else m_ExtraFlags &= ~PLAYER_EXTRA_ACCEPT_WHISPERS;
    }
    bool IsGameMaster() const
    {
        return m_ExtraFlags & PLAYER_EXTRA_GM_ON;
    }
    void SetGameMaster(bool on);
    bool isGMChat() const
    {
        return m_ExtraFlags & PLAYER_EXTRA_GM_CHAT;
    }
    void SetGMChat(bool on)
    {
        if (on) m_ExtraFlags |= PLAYER_EXTRA_GM_CHAT; else m_ExtraFlags &= ~PLAYER_EXTRA_GM_CHAT;
    }
    bool isTaxiCheater() const
    {
        return m_ExtraFlags & PLAYER_EXTRA_TAXICHEAT;
    }
    void SetTaxiCheater(bool on)
    {
        if (on) m_ExtraFlags |= PLAYER_EXTRA_TAXICHEAT; else m_ExtraFlags &= ~PLAYER_EXTRA_TAXICHEAT;
    }
    bool isGMVisible() const
    {
        return !(m_ExtraFlags & PLAYER_EXTRA_GM_INVISIBLE);
    }
    void SetGMVisible(bool on);
    void SetPvPDeath(bool on)
    {
        if (on) m_ExtraFlags |= PLAYER_EXTRA_PVP_DEATH; else m_ExtraFlags &= ~PLAYER_EXTRA_PVP_DEATH;
    }

    void GiveXP(uint32 xp, Unit* victim, float group_rate = 1.0f);
    void GiveLevel(uint8 level);
    bool IsMaxLevel() const;

    void InitStatsForLevel(bool reapplyMods = false);
    void RemoveSpecializationSpells();

    // .cheat command related
    bool GetCommandStatus(uint32 command) const
    {
        return _activeCheats & command;
    }
    void SetCommandStatusOn(uint32 command)
    {
        _activeCheats |= command;
    }
    void SetCommandStatusOff(uint32 command)
    {
        _activeCheats &= ~command;
    }

     // PlayedTimeReward
    uint32 ptr_Interval;

    // Played Time Stuff
    time_t m_logintime;
    time_t m_Last_tick;
    uint32 m_Played_time [MAX_PLAYED_TIME_INDEX];
    uint32 GetTotalPlayedTime() const
    {
        return m_Played_time [PLAYED_TIME_TOTAL];
    }
    uint32 GetLevelPlayedTime() const
    {
        return m_Played_time [PLAYED_TIME_LEVEL];
    }

    void setDeathState(DeathState s);                   // overwrite Unit::setDeathState

    float GetRestBonus() const { return m_rest_bonus; }
    void SetRestBonus(float rest_bonus_new);

    bool HasRestFlag(RestFlag restFlag) const { return (_restFlagMask & restFlag) != 0; }
    void SetRestFlag(RestFlag restFlag, uint32 triggerId = 0);
    void RemoveRestFlag(RestFlag restFlag);

    uint32 GetXPRestBonus(uint32 xp);
    uint32 GetInnTriggerId() const { return inn_triggerId; }

    Pet* GetPet() const;
    Pet* SummonPet(uint32 entry, float x, float y, float z, float ang, uint32 despwtime);
    void RemovePet(PetRemoveMode mode, int32 flags = PET_REMOVE_FLAG_NONE);

    PhaseMgr& GetPhaseMgr()
    {
        return phaseMgr;
    }

    /// Handles said message in regular chat based on declared language and in config pre-defined Range.
    void Say(std::string const& text, Language language, WorldObject const* = nullptr) override;
    void Say(uint32 textId, WorldObject const* target = nullptr) override;
    /// Handles yelled message in regular chat based on declared language and in config pre-defined Range.
    void Yell(std::string const& text, Language language, WorldObject const* = nullptr) override;
    void Yell(uint32 textId, WorldObject const* target = nullptr) override;
    /// Outputs an universal text which is supposed to be an action.
    void TextEmote(std::string const& text, WorldObject const* = nullptr, bool = false) override;
    void TextEmote(uint32 textId, WorldObject const* target = nullptr, bool isBossEmote = false) override;
    /// Handles whispers from Addons and players based on sender, receiver's guid and language.
    void Whisper(std::string const& text, Language language, Player* receiver, bool = false) override;
    void Whisper(uint32 textId, Player* target, bool isBossWhisper = false) override;
    void WhisperAddon(std::string const& text, std::string const& prefix, Player* receiver);

    void SendPersonalMessage(std::string const& text, ChatMsg type, Language lang);
    void SendPersonalMessage(uint32 text, ChatMsg type, Language lang)
    {
        SendPersonalMessage(GetSession()->GetTrinityString(text), type, lang);
    };

    /*********************************************************/
    /***                    STORAGE SYSTEM                 ***/
    /*********************************************************/

    void SetVirtualItemSlot(uint8 i, Item* item);
    void SetSheath(SheathState sheathed);             // overwrite Unit version
    uint8 FindEquipSlot(ItemTemplate const* proto, uint32 slot, bool swap) const;
    uint32 GetItemCount(uint32 item, bool inBankAlso = false, Item* skipItem = NULL) const;
    uint32 GetItemCountWithLimitCategory(uint32 limitCategory, Item* skipItem = NULL) const;
    Item* GetItemByGuid(ObjectGuid guid) const;
    Item* GetItemByEntry(uint32 entry) const;
    Item* GetItemByPos(uint16 pos) const;
    Item* GetItemByPos(uint8 bag, uint8 slot) const;
    Item* GetUseableItemByPos(uint8 bag, uint8 slot) const;
    Bag*  GetBagByPos(uint8 slot) const;
    Item* GetWeaponForAttack(WeaponAttackType attackType, bool useable = false) const;
    Item* GetShield(bool useable = false) const;
    static uint8 GetAttackBySlot(uint8 slot);        // MAX_ATTACK if not weapon slot
    std::vector<Item*> &GetItemUpdateQueue()
    {
        return m_itemUpdateQueue;
    }
    static bool IsInventoryPos(uint16 pos)
    {
        return IsInventoryPos(pos >> 8, pos & 255);
    }
    static bool IsInventoryPos(uint8 bag, uint8 slot);
    static bool IsEquipmentPos(uint16 pos)
    {
        return IsEquipmentPos(pos >> 8, pos & 255);
    }
    static bool IsEquipmentPos(uint8 bag, uint8 slot);
    static bool IsBagPos(uint16 pos);
    static bool IsBankPos(uint16 pos)
    {
        return IsBankPos(pos >> 8, pos & 255);
    }
    static bool IsBankPos(uint8 bag, uint8 slot);
    bool IsValidPos(uint16 pos, bool explicit_pos)
    {
        return IsValidPos(pos >> 8, pos & 255, explicit_pos);
    }
    bool IsValidPos(uint8 bag, uint8 slot, bool explicit_pos);
    uint8 GetBankBagSlotCount() const
    {
        return GetByteValue(PLAYER_BYTES_2, 2);
    }
    void SetBankBagSlotCount(uint8 count)
    {
        SetByteValue(PLAYER_BYTES_2, 2, count);
    }
    //BattlePay
    uint64 GetDonateTokens() const;
    void DestroyDonateTokenCount(uint64 count);
    void AddDonateTokenCount(uint64 count);
    bool HasItemCount(uint32 item, uint32 count = 1, bool inBankAlso = false) const;
    bool HasItemFitToSpellRequirements(SpellInfo const* spellInfo, Item const* ignoreItem = NULL) const;
    bool CanNoReagentCast(SpellInfo const* spellInfo) const;
    bool HasItemOrGemWithIdEquipped(uint32 item, uint32 count, uint8 except_slot = NULL_SLOT) const;
    bool HasItemOrGemWithLimitCategoryEquipped(uint32 limitCategory, uint32 count, uint8 except_slot = NULL_SLOT) const;
    InventoryResult CanTakeMoreSimilarItems(Item* pItem) const
    {
        return CanTakeMoreSimilarItems(pItem->GetEntry(), pItem->GetCount(), pItem);
    }
    InventoryResult CanTakeMoreSimilarItems(uint32 entry, uint32 count) const
    {
        return CanTakeMoreSimilarItems(entry, count, NULL);
    }
    InventoryResult CanStoreNewItem(uint8 bag, uint8 slot, ItemPosCountVec& dest, uint32 item, uint32 count, uint32* no_space_count = NULL) const;
    InventoryResult CanStoreItem(uint8 bag, uint8 slot, ItemPosCountVec& dest, Item* pItem, bool swap = false) const;
    InventoryResult CanStoreItems(Item** pItem, int count) const;
    InventoryResult CanEquipNewItem(uint8 slot, uint16& dest, uint32 item, bool swap) const;
    InventoryResult CanEquipItem(uint8 slot, uint16& dest, Item* pItem, bool swap, bool not_loading = true) const;

    InventoryResult CanEquipUniqueItem(Item* pItem, uint8 except_slot = NULL_SLOT, uint32 limit_count = 1) const;
    InventoryResult CanEquipUniqueItem(ItemTemplate const* itemProto, uint8 except_slot = NULL_SLOT, uint32 limit_count = 1) const;
    InventoryResult CanUnequipItems(uint32 item, uint32 count) const;
    InventoryResult CanUnequipItem(uint16 src, bool swap) const;
    InventoryResult CanBankItem(uint8 bag, uint8 slot, ItemPosCountVec& dest, Item* pItem, bool swap, bool not_loading = true) const;
    InventoryResult CanUseItem(Item* pItem, bool not_loading = true) const;
    InventoryResult CanUseItem(ItemTemplate const* pItem) const;
    InventoryResult CanRollForItemInLFG(ItemTemplate const* item, WorldObject const* lootedObject) const;
    Item* StoreNewItem(ItemPosCountVec const& pos, uint32 item, bool update, int32 randomPropertyId = 0, AllowedLooterSet const& allowedLooters = AllowedLooterSet());
    Item* StoreNewItem(Item* item);
    Item* StoreItem(ItemPosCountVec const& pos, Item* pItem, bool update);
    Item* EquipNewItem(uint16 pos, uint32 item, bool update);
    Item* EquipItem(uint16 pos, Item* pItem, bool update);
    uint32 GetItemLevel(Item* item) const;
    void UpdateItemLevel(Item* item);
    void AutoUnequipOffhandIfNeed(bool force = false);
    bool StoreNewItemInBestSlots(uint32 item_id, uint32 item_count);
    void AutoStoreLoot(uint8 bag, uint8 slot, uint32 loot_id, LootStore const& store, ItemPickupSourceType sourceType, uint32 sourceId, bool broadcast = false, uint32 guildPeckChance = 0);
    void AutoStoreLoot(uint32 loot_id, LootStore const& store, ItemPickupSourceType sourceType, uint32 sourceId, bool broadcast = false, uint32 guildPeckChance = 0)
    {
        AutoStoreLoot(NULL_BAG, NULL_SLOT, loot_id, store, sourceType, sourceId, broadcast, guildPeckChance);
    }
    void StoreLootItem(uint8 lootSlot, Loot* loot, Object* src = nullptr, AELootResult* lootResult = nullptr);

    InventoryResult CanTakeMoreSimilarItems(uint32 entry, uint32 count, Item* pItem, uint32* no_space_count = NULL) const;
    InventoryResult CanStoreItem(uint8 bag, uint8 slot, ItemPosCountVec& dest, uint32 entry, uint32 count, Item* pItem = NULL, bool swap = false, uint32* no_space_count = NULL) const;

    void AddRefundReference(ObjectGuid it);
    void DeleteRefundReference(ObjectGuid it);

    /// send initialization of new currency for client
    void SendNewCurrency(uint32 id) const;
    /// send full data about all currencies to client
    void SendCurrencies() const;
    /// send conquest currency points and their cap week/arena
    void SendPvpRewards() const;
    /// return count of currency witch has plr
    uint32 GetCurrency(uint32 id, bool usePrecision) const;
    /// return count of currency gaind on current week
    uint32 GetCurrencyOnWeek(uint32 id, bool usePrecision) const;
    /// return week cap by currency id
    uint32 GetCurrencyWeekCap(uint32 id, bool usePrecision) const;
    /// return count of currency gaind on current season
    uint32 GetCurrencyOnSeason(uint32 id, bool usePrecision) const;
    /// return presence related currency
    bool HasCurrency(uint32 id, uint32 count) const;
    /// initialize currency count for custom initialization at create character
    void SetCurrency(uint32 id, uint32 count, bool printLog = true);
    void ResetCurrencyWeekCap();
    void ModifyCurrencyFlag(uint32 id, uint8 flag);

    /**
      * @name   ModifyCurrency
      * @brief  Change specific currency and send result to client

      * @param  id currency entry from CurrencyTypes.dbc
      * @param  count integer value for adding/removing curent currency
      * @param  printLog used on SMSG_UPDATE_CURRENCY
      * @param  ignore gain multipliers
      * @param  ignore gain multipliers
      */
    void ModifyCurrency(uint32 id, int32 count, bool printLog = true, bool ignoreMultipliers = false, bool ignoreLimit = false);

    void ApplyEquipCooldown(Item* pItem);
    void QuickEquipItem(uint16 pos, Item* pItem);
    void VisualizeItem(uint8 slot, Item* pItem);
    void SetVisibleItemSlot(uint8 slot, Item* pItem);
    Item* BankItem(ItemPosCountVec const& dest, Item* pItem, bool update);
    void RemoveItem(uint8 bag, uint8 slot, bool update);
    void MoveItemFromInventory(uint8 bag, uint8 slot, bool update);
    // in trade, auction, guild bank, mail....
    void MoveItemToInventory(ItemPosCountVec const& dest, Item* pItem, bool update, bool in_characterInventoryDB = false);
    // in trade, guild bank, mail....
    void RemoveItemDependentAurasAndCasts(Item* pItem);
    void DestroyItem(uint8 bag, uint8 slot, bool update);
    void DestroyItemCount(uint32 item, uint32 count, bool update, bool unequip_check = false);
    void DestroyItemCount(Item* item, uint32& count, bool update);
    void DestroyConjuredItems(bool update);
    void DestroyZoneLimitedItem(bool update, uint32 new_zone);
    void SplitItem(uint16 src, uint16 dst, uint32 count);
    void SwapItem(uint16 src, uint16 dst);
    void AddItemToBuyBackSlot(Item* pItem);
    Item* GetItemFromBuyBackSlot(uint32 slot);
    void RemoveItemFromBuyBackSlot(uint32 slot, bool del);
    void SendEquipError(InventoryResult msg, Item* pItem, Item* pItem2 = NULL, uint32 itemid = 0);
    void SendBuyError(BuyResult msg, Creature* creature, uint32 item, uint32 param);
    void SendSellError(SellResult msg, Creature* creature, ObjectGuid guid);
    void AddWeaponProficiency(uint32 newflag)
    {
        m_WeaponProficiency |= newflag;
    }
    void AddArmorProficiency(uint32 newflag)
    {
        m_ArmorProficiency |= newflag;
    }
    uint32 GetWeaponProficiency() const
    {
        return m_WeaponProficiency;
    }
    uint32 GetArmorProficiency() const
    {
        return m_ArmorProficiency;
    }
    bool IsUseEquipedWeapon(bool mainhand) const;
    bool IsTwoHandUsed() const;
    void SendNewItem(Item* item, uint32 count, bool received, bool created, bool broadcast = false);
    bool BuyItemFromVendorSlot(ObjectGuid vendorguid, uint32 vendorslot, uint32 item, uint8 count, uint8 bag, uint8 slot);
    bool BuyCurrencyFromVendorSlot(ObjectGuid vendorGuid, uint32 vendorSlot, uint32 currency, uint32 count);
    bool _StoreOrEquipNewItem(uint32 vendorslot, uint32 item, uint8 count, uint8 bag, uint8 slot, int32 price, ItemTemplate const* pProto, Creature* pVendor, VendorItem const* crItem, bool bStore);

    float GetReputationPriceDiscount(Creature const* creature) const;

    Player* GetTrader() const;
    TradeData* GetTradeData() const { return m_trade; }
    void TradeCancel(bool sendback);

    CinematicMgr* GetCinematicMgr() const { return _cinematicMgr.get(); }

    void UpdateEnchantTime(uint32 time);
    void UpdateSoulboundTradeItems();
    void UpdateItemDuration(uint32 time, bool realtimeonly = false);
    void AddEnchantmentDurations(Item* item);
    void RemoveEnchantmentDurations(Item* item);
    void RemoveArenaEnchantments(EnchantmentSlot slot);
    void AddEnchantmentDuration(Item* item, EnchantmentSlot slot, uint32 duration);
    void ApplyEnchantment(Item* item, EnchantmentSlot slot, bool apply, bool apply_dur = true, bool ignore_condition = false);
    void ApplyEnchantment(Item* item, bool apply);
    void ApplyReforgeEnchantment(Item* item, bool apply, uint32 ilvl = 0);
    void UpdateSkillEnchantments(uint16 skill_id, uint16 curr_value, uint16 new_value);
    void SendEnchantmentDurations();
    void BuildEnchantmentsInfoData(WorldPacket* data);
    void AddItemDurations(Item* item);
    void RemoveItemDurations(Item* item);
    void SendItemDurations();
    void LoadCorpse(PreparedQueryResult result);
    void LoadPet();

    bool AddItem(uint32 itemId, uint32 count);

    uint32 m_stableSlots;

    /*********************************************************/
    /***                    GOSSIP SYSTEM                  ***/
    /*********************************************************/

    void PrepareGossipMenu(WorldObject* source, uint32 menuId = 0, bool showQuests = false);
    void SendPreparedGossip(WorldObject* source);
    void OnGossipSelect(WorldObject* source, uint32 gossipListId, uint32 menuId);

    uint32 GetGossipTextId(uint32 menuId, WorldObject* source);
    uint32 GetGossipTextId(WorldObject* source);
    static uint32 GetDefaultGossipMenuForSource(WorldObject* source);

    /*********************************************************/
    /***                    QUEST SYSTEM                   ***/
    /*********************************************************/

    int32 GetQuestLevel(Quest const* quest) const
    {
        return quest && (quest->GetQuestLevel() > 0) ? quest->GetQuestLevel() : GetLevel();
    }

    void PrepareQuestMenu(ObjectGuid guid);
    void SendPreparedQuest(WorldObject* source);
    bool IsActiveQuest(uint32 quest_id) const;
    Quest const* GetNextQuest(Object const* questGiver, Quest const* quest) const;
    bool CanSeeStartQuest(Quest const* quest);
    bool CanTakeQuest(Quest const* quest, bool msg);
    bool CanAddQuest(Quest const* quest, bool msg);
    bool CanCompleteQuest(uint32 quest_id);
    bool CanCompleteRepeatableQuest(Quest const* quest);
    bool CanRewardQuest(Quest const* quest, bool msg);
    bool CanRewardQuest(Quest const* quest, uint32 rewardId, bool msg);
    void AddQuestAndCheckCompletion(Quest const* quest, Object* questGiver);
    void AddQuest(Quest const* quest, Object* questGiver);
    void CompleteQuest(uint32 quest_id, bool completely = false, bool fromCommand = false);
    void IncompleteQuest(uint32 quest_id);
    bool CanSelectQuestPackageItem(QuestPackageItemEntry const* questPackageItem) const;
    void RewardQuest(Quest const* quest, uint32 reward, Object* questGiver, bool announce = true);
    void FailQuest(uint32 quest_id);

    bool SatisfyQuestSkill(Quest const* qInfo, bool msg) const;
    bool SatisfyQuestLevel(Quest const* qInfo, bool msg);
    bool SatisfyQuestLog(bool msg);
    bool SatisfyQuestDependentQuests(Quest const* qInfo, bool msg) const;
    bool SatisfyQuestPreviousQuest(Quest const* qInfo, bool msg) const;
    bool SatisfyQuestDependentPreviousQuests(Quest const* qInfo, bool msg) const;
    bool SatisfyQuestClass(Quest const* qInfo, bool msg) const;
    bool SatisfyQuestRace(Quest const* qInfo, bool msg);
    bool SatisfyQuestReputation(Quest const* qInfo, bool msg);
    bool SatisfyQuestStatus(Quest const* qInfo, bool msg);
    bool SatisfyQuestConditions(Quest const* qInfo, bool msg);
    bool SatisfyQuestTimed(Quest const* qInfo, bool msg);
    bool SatisfyQuestExclusiveGroup(Quest const* qInfo, bool msg);
    bool SatisfyQuestDay(Quest const* qInfo, bool msg);
    bool SatisfyQuestWeek(Quest const* qInfo, bool msg);
    bool SatisfyQuestMonth(Quest const* qInfo, bool msg);
    bool SatisfyQuestSeasonal(Quest const* qInfo, bool msg);
    bool GiveQuestSourceItem(Quest const* quest);
    bool TakeQuestSourceItem(uint32 questId, bool msg);
    bool GetQuestRewardStatus(uint32 quest_id) const;

    QuestStatus GetQuestStatus(uint32 quest_id) const;
    void SetQuestStatus(uint32 quest_id, QuestStatus status, bool update = true);
    QuestGiverStatus GetQuestDialogStatus(Object const* questgiver);
    void RemoveActiveQuest(uint32 quest_id, bool update = true, bool removeFromQuestLog = false);
    void RemoveRewardedQuest(uint32 quest_id, bool update = true);
    void SendQuestUpdate(uint32 questId);
    void DestroyQuestItems(uint32 questId);

    void SetDailyQuestStatus(uint32 quest_id);
    bool IsDailyQuestDone(uint32 quest_id) const;
    void SetWeeklyQuestStatus(uint32 quest_id);
    bool IsWeeklyQuestDone(uint32 quest_id) const;
    void SetMonthlyQuestStatus(uint32 quest_id);
    bool IsMonthlyQuestDone(uint32 quest_id) const;
    void SetSeasonalQuestStatus(uint32 quest_id);
    void ResetDailyQuestStatus();
    void ResetWeeklyQuestStatus();
    void ResetMonthlyQuestStatus();
    void ResetSeasonalQuestStatus(uint16 event_id);

    uint16 FindQuestSlot(uint32 quest_id) const;
    uint32 GetQuestSlotQuestId(uint16 slot) const;
    uint32 GetQuestSlotState(uint16 slot) const;
    uint16 GetQuestSlotCounter(uint16 slot, uint8 counter) const;
    uint32 GetQuestSlotTime(uint16 slot) const;
    void SetQuestSlot(uint16 slot, uint32 quest_id, uint32 timer = 0);
    void SetQuestSlotCounter(uint16 slot, uint8 counter, uint16 count);
    void SetQuestSlotState(uint16 slot, uint32 state);
    void RemoveQuestSlotState(uint16 slot, uint32 state);
    void SetQuestSlotTimer(uint16 slot, uint32 timer);
    void SwapQuestSlot(uint16 slot1, uint16 slot2);

    uint16 GetReqKillOrCastCurrentCount(uint32 quest_id, int32 entry);
    void AreaExploredOrEventHappens(uint32 questId);
    void GroupEventHappens(uint32 questId, WorldObject const* pEventObject);
    void ItemAddedQuestCheck(uint32 entry, uint32 count);
    void ItemRemovedQuestCheck(uint32 entry, uint32 count);
    void KilledMonster(CreatureTemplate const* cInfo, ObjectGuid guid);
    void KilledMonsterCredit(uint32 entry, ObjectGuid guid = ObjectGuid::Empty, uint32 count = 1);
    void KilledPlayerCredit();
    void KillCreditGO(uint32 entry, ObjectGuid guid = ObjectGuid::Empty);
    void TalkedToCreature(uint32 entry, ObjectGuid guid);
    void MoneyChanged(uint32 value);
    void ReputationChanged(FactionEntry const* factionEntry);
    void ReputationChangedQuestCheck(FactionEntry const* factionEntry);
    bool HasQuestForItem(uint32 itemId) const;
    bool HasQuestForGO(int32 goId) const;
    void UpdateForQuestWorldObjects();
    bool CanShareQuest(uint32 questId) const;
    void QuestObjectiveSatisfy(uint32 objectId, uint32 amount, uint8 type = 0u, uint64 guid = 0u);

    bool IsQuestObjectiveComplete(Quest const* quest, QuestObjective const& objective) const;

    void SendQuestComplete(Quest const* quest);
    void SendQuestComplete(uint32 questId) const;
    void SendQuestReward(Quest const* quest, uint32 XP);
    void SendQuestFailed(uint32 questId, InventoryResult reason = EQUIP_ERR_OK);
    void SendQuestTimerFailed(uint32 questId);
    void SendCanTakeQuestResponse(QuestFailedReason msg) const;
    void SendQuestConfirmAccept(Quest const* quest, Player* pReceiver);
    void SendPushToPartyResponse(Player* player, uint8 msg);
    void SendQuestUpdateAddCredit(Quest const* quest, QuestObjective const* objective, ObjectGuid guid, uint16 oldCount, uint16 addCount);
    void SendQuestUpdateAddCreditSimple(Quest const* quest, QuestObjective const* objective);
    void SendQuestUpdateAddPlayer(Quest const* quest, QuestObjective const* objective, uint16 oldCount, uint16 addCount);
    void SendQuestGiverStatusMultiple();

    ObjectGuid GetDivider() const
    {
        return m_divider;
    }
    void SetDivider(ObjectGuid guid)
    {
        m_divider = guid;
    }

    uint32 GetInGameTime() const
    {
        return m_ingametime;
    }
    void SetInGameTime(uint32 time)
    {
        m_ingametime = time;
    }

    void AddTimedQuest(uint32 questId)
    {
        m_timedquests.insert(questId);
    }
    void RemoveTimedQuest(uint32 questId)
    {
        m_timedquests.erase(questId);
    }

    void SaveCUFProfile(uint8 id, CUFProfile* profile)
    {
        delete _CUFProfiles [id]; _CUFProfiles [id] = profile;
    } ///> Replaces a CUF profile at position 0-4
    CUFProfile* GetCUFProfile(uint8 id) const
    {
        return _CUFProfiles [id];
    } ///> Retrieves a CUF profile at position 0-4
    uint8 GetCUFProfilesCount() const
    {
        uint8 count = 0;
        for (uint8 i = 0; i < MAX_CUF_PROFILES; ++i)
            if (_CUFProfiles [i])
                ++count;
        return count;
    }

    bool HasPvPForcingQuest() const;

    /*********************************************************/
    /***                   LOAD SYSTEM                     ***/
    /*********************************************************/

    bool LoadFromDB(ObjectGuid guid, CharacterDatabaseQueryHolder const& holder);
    bool isBeingLoaded() const;

    void Initialize(ObjectGuid::LowType guid);
    static uint32 GetUInt32ValueFromArray(Tokenizer const& data, uint16 index);
    static float  GetFloatValueFromArray(Tokenizer const& data, uint16 index);
    static uint32 GetZoneIdFromDB(ObjectGuid guid);
    static uint32 GetLevelFromDB(ObjectGuid guid);
    static bool   LoadPositionFromDB(uint32& mapid, float& x, float& y, float& z, float& o, bool& in_flight, ObjectGuid guid);

    static bool IsValidGender(uint8 Gender)
    {
        return Gender <= GENDER_FEMALE;
    }
    static bool IsValidClass(uint8 Class)
    {
        return (1 << (Class - 1)) & CLASSMASK_ALL_PLAYABLE;
    }
    static bool IsValidRace(uint8 Race)
    {
        return (1 << (Race - 1)) & RACEMASK_ALL_PLAYABLE;
    }

    /*********************************************************/
    /***                   SAVE SYSTEM                     ***/
    /*********************************************************/

    void SaveToDB(bool create = false);
    void SaveInventoryAndGoldToDB(CharacterDatabaseTransaction trans);                    // fast save function for item/money cheating preventing
    void SaveGoldToDB(CharacterDatabaseTransaction trans);

    static void SetUInt32ValueInArray(Tokenizer& data, uint16 index, uint32 value);
    static void Customize(ObjectGuid guid, uint8 gender, uint8 skin, uint8 face, uint8 hairStyle, uint8 hairColor, uint8 facialHair);
    static void SavePositionInDB(uint32 mapid, float x, float y, float z, float o, uint32 zone, ObjectGuid guid);

    static void DeleteFromDB(ObjectGuid playerguid, uint32 accountId, bool updateRealmChars = true, bool deleteFinally = false);
    static void DeleteOldCharacters(bool startup = false);
    static void DeleteOldCharacters(uint32 keepDays, bool startup);

    bool m_mailsLoaded;
    bool m_mailsUpdated;

    void SetBindPoint(ObjectGuid guid);
    void SendTalentWipeConfirm(ObjectGuid guid, bool resetType);
    void ResetPetTalents();
    void RegenerateAll();
    void RegenerateHealth();
    void Regenerate(Powers power);
    uint32 GetHealthRegenFromItems() const { return m_baseHealthRegen; }
    void setRegenTimerCount(uint32 time)
    {
        m_regenTimerCount = time;
    }
    void setWeaponChangeTimer(uint32 time)
    {
        m_weaponChangeTimer = time;
    }

    uint64 GetMoney() const { return GetUInt64Value(PLAYER_FIELD_COINAGE); }
    bool ModifyMoney(int64 amount, bool sendError = true);
    bool HasEnoughMoney(uint64 amount) const { return (GetMoney() >= amount); }
    bool HasEnoughMoney(int64 amount) const;
    void SetMoney(uint64 value);

    RewardedQuestSet const& getRewardedQuests() const
    {
        return m_RewardedQuests;
    }
    QuestStatusMap& getQuestStatusMap()
    {
        return m_QuestStatus;
    }

    size_t GetRewardedQuestCount() const
    {
        return m_RewardedQuests.size();
    }
    bool IsQuestRewarded(uint32 quest_id) const;

    Unit* GetSelectedUnit() const;
    Player* GetSelectedPlayer() const;

    void SetTarget(ObjectGuid /*guid*/) override { } /// Used for serverside target changes, does not apply to players
        void SetSelection(ObjectGuid guid)
    {
        SetGuidValue(UNIT_FIELD_TARGET, guid);
    }

    uint8 GetComboPoints() const
    {
        return m_comboPoints;
    }
    Unit* GetComboTarget() const
    {
        return const_cast<Player*>(this)->GetValidComboTarget();
    }
    ObjectGuid GetComboTargetGUID() const
    {
        return m_comboTarget ? m_comboTargetGuid : ObjectGuid::Empty;   // Never touch the pointer
    }

    void AddComboPoints(Unit* target, int8 count, Spell* spell = NULL);
    void ClearComboPoints();
    void SendComboPoints();

    void SendMailResult(uint32 mailId, MailResponseType mailAction, MailResponseResult mailError, uint32 equipError = 0, uint32 item_guid = 0, uint32 item_count = 0);
    void SendNewMail();
    void UpdateNextMailTimeAndUnreads();
    void AddNewMailDeliverTime(time_t deliver_time);
    bool IsMailsLoaded() const
    {
        return m_mailsLoaded;
    }

    void RemoveMail(uint32 id);

    void AddMail(Mail* mail)
    {
        m_mail.push_front(mail);
    }// for call from WorldSession::SendMailTo
    uint32 GetMailSize()
    {
        return m_mail.size();
    }
    Mail* GetMail(uint32 id);

    PlayerMails::iterator GetMailBegin()
    {
        return m_mail.begin();
    }
    PlayerMails::iterator GetMailEnd()
    {
        return m_mail.end();
    }

    1990|
PlayerMails GetMail() const
{
    return m_mail;
}

PlayerMails GetMailFromSender(uint64 senderGuid);

void SendMail(Mail* mail);

void SendMail(Mail* mail, uint32 mailTemplateId, bool isAuction = false);

void RemoveMailById(uint32 mailId);

void AddNewMailDeliverTime(time_t deliver_time);

void AddNewMailCount(uint32 count);

void SetNewMailDeliverTime(time_t deliver_time)
{
    m_nextMailDelivereTime = deliver_time;
}

time_t GetNewMailDeliverTime() const
{
    return m_nextMailDelivereTime;
}

bool HasNewMail() const
{
    return (m_unReadMails != 0);
}

uint8 GetNewMailCount() const
{
    return m_unReadMails;
}

void AddNewItemCount(uint32 count, bool send = false);

void ClearNewItemCount(bool send = false);

uint32 GetNewItemCount() const
{
    return m_newItems;
}

bool IsInSameRaidWith(Player const* player) const;

bool IsInSameGroupWith(Player const* player) const;

bool IsInSameGroupWith(ObjectGuid const& guid) const;

bool IsInSameGroupWith(ObjectGuid guid) const;

bool IsInSameGroupWith(Pet const* pet) const;

bool IsInSameGroupWith(Group const* group) const;

bool IsGroupVisibleFor(Player const* p) const;

bool IsInSamePartyWith(Player const* player) const
{
    return IsInSameGroupWith(player);
}

bool IsInSamePartyWith(ObjectGuid const& guid) const
{
    return IsInSameGroupWith(guid);
}

bool IsInSamePartyWith(ObjectGuid guid) const
{
    return IsInSameGroupWith(guid);
}

bool IsInSamePartyWith(Pet const* pet) const
{
    return IsInSameGroupWith(pet);
}

bool IsInSameRaidWith(ObjectGuid const& guid) const;

bool IsInSameRaidWith(ObjectGuid guid) const;

bool IsInSameRaidWith(Pet const* pet) const;

bool IsInSameRaidWith(Group const* group) const;

void UninviteFromGroup() const;

static void RemoveFromGroup(Group* group, ObjectGuid guid, RemoveMethod method = GROUP_REMOVEMETHOD_DEFAULT, ObjectGuid kicker = ObjectGuid::Empty, char const* reason = NULL);

void RemoveFromGroup(RemoveMethod method = GROUP_REMOVEMETHOD_DEFAULT);

void SendUpdateToOutOfRangeGroupMembers();

void SendUpdateToOutOfRangeGroupMembers(Unit* creatureOrPlayer);

void SendInstanceGroupSizeChanged();

void SetBattlegroundOrBattlefieldRaid(Group* group, int8 subgroup = -1);

void SetOriginalGroup(Group* group, int8 subgroup = -1);

Group* GetBattlegroundOrBattlefieldRaid() const
{
    return m_bgData.bgRaid;
}

Group* GetOriginalGroup() const
{
    return m_originalGroup;
}

GroupReference& GetGroupRef(GroupSlot slot)
{
    return slot == GroupSlot::Original ? m_group : m_groupInstance;
}

GroupReference const& GetGroupRef(GroupSlot slot) const
{
    return slot == GroupSlot::Original ? m_group : m_groupInstance;
}

void SetGroup(Group* group, GroupSlot slot = GroupSlot::Original);

void SetGroupInvite(Group* group);

Group* GetGroupInvite() const
{
    return m_groupInvite;
}

uint32 GetGroupUpdateFlag() const
{
    return m_groupUpdateMask;
}

void SetGroupUpdateFlag(uint32 flag)
{
    m_groupUpdateMask |= flag;
}

void RemoveGroupUpdateFlag(uint32 flag)
{
    m_groupUpdateMask &= ~flag;
}

Player* GetNextRandomRaidMember(float radius);

PartyResult CanUninviteFromGroup() const;

// Battleground
enum BattlegroundState
{
    STATE_NONE = 0,
    STATE_IN_QUEUE = 1,
    STATE_IN_BATTLEGROUND = 2,
    STATE_IN_ARENA = 3
};

BattlegroundState GetBattlegroundState() const;

Battleground* GetBattleground() const
{
    return m_bgData.bgInstanceID ? sBattlegroundMgr->GetBattleground(m_bgData.bgInstanceID, m_bgData.bgTypeID) : NULL;
}

uint32 GetBattlegroundId() const
{
    return m_bgData.bgInstanceID;
}

BattlegroundTypeId GetBattlegroundTypeId() const
{
    return m_bgData.bgTypeID;
}

BattlegroundQueueTypeId GetBattlegroundQueueTypeId(uint16 battlegroundQueueTypeId) const;

uint32 GetBattlegroundQueueIndex(uint16 battlegroundQueueTypeId) const;

uint32 GetBattlegroundQueueId(uint32 index) const;

void SetBattlegroundId(uint32 val, BattlegroundTypeId bgTypeId);

uint32 AddBattlegroundQueueId(uint32 val, BattlegroundQueueTypeId bgQueueTypeId);

bool RemoveBattlegroundQueueId(BattlegroundQueueTypeId val);

void SetBgRaid(Group* group);

void SetBgTeam(uint32 team);

uint32 GetBgTeam() const
{
    return m_bgData.bgTeam;
}

bool IsInBattleground() const
{
    return m_bgData.bgInstanceID != 0;
}

bool IsInArena() const
{
    return m_bgData.bgTypeID == BATTLEGROUND_AA;
}

bool InBattlegroundQueue() const
{
    for (uint32 i = 0; i < PLAYER_MAX_BATTLEGROUND_QUEUES; ++i)
        if (m_bgBattlegroundQueueID [i].bgQueueTypeId != BATTLEGROUND_QUEUE_NONE)
            return true;
    return false;
}

BattlegroundQueueTypeId GetBattlegroundQueueTypeId(uint32 index) const;

uint32 GetBattlegroundQueueJoinTime(uint32 index) const;

void SetBattlegroundQueueJoinTime(uint32 index, uint32 time);

void RemoveBattlegroundQueueJoinTime(uint32 index);

void SetBattlegroundEntryPoint();

void SetBGTeam(uint32 team);

WorldLocation const& GetBattlegroundEntryPoint() const
{
    return m_bgData.joinPos;
}

bool IsUsingLfg() const;

bool InArenaQueue() const
{
    for (uint32 i = 0; i < PLAYER_MAX_BATTLEGROUND_QUEUES; ++i)
        if (m_bgBattlegroundQueueID [i].bgQueueTypeId != BATTLEGROUND_QUEUE_NONE && m_bgBattlegroundQueueID [i].bgQueueTypeId.IsArena())
            return true;
    return false;
}

bool HasFreeBattlegroundQueueId() const;

void UnsummonPetTemporaryIfAny();

bool GetBGAccessByLevel(BattlegroundTypeId bgTypeId) const;

bool CanJoinToBattlegroundQueue(Battleground const* bg, BattlegroundQueueTypeId bgQueueTypeId, uint32 MinPlayerCount, uint32 MaxPlayerCount, bool isRated, uint32 arenaSlot);

bool CanReportAfkDueToLimit() const;

void ReportedAfkBy(Player const* reporter);

void ClearAfkReports();

bool CanUseBattlegroundObject(GameObject* gameobject);

bool isTotalImmune() const
{
    return HasAura(SPELL_AURA_SCHOOL_IMMUNITY) || HasAura(SPELL_AURA_PHASE);
}

bool CanUseBattlegroundObject();

bool CanCaptureTowerPoint();

bool HasToken(uint32 tokenId) const;

void RemoveToken(uint32 tokenId);

void AddToken(uint32 tokenId);

// wargame
enum class WargameRequestType
{
    Random,
    Specific
};

void SendWargameRequest(Player* player, WargameRequestType type, uint64 arenaTeamId = 0) const;

void SendWargameRequestResponse(Player* player, bool accepted) const;

void StartWargame(Player* friendPlayer, uint64 arenaTeamId = 0);

void SendWargameResult(bool win);

void UpdateWarGameEndTime();

void SetWarGameSide(uint32 side) { m_wargameSide = side; }

uint32 GetWarGameSide() const { return m_wargameSide; }

void CleanupAfterWarGame();

void SendBattleGroundPoints() const;

void SendPvpOptions();

void SendPvpOptions(bool enable); // Enable/disable battlegrounds/arens/rated-bgs

void SetDrunkValue(uint16 newDrunkValue, uint32 itemId = 0);

uint16 GetDrunkValue() const
{
    return m_drunk;
}

DrunkenState GetDrunkenstateByValue(uint16 value) const;

    10|/// Returns the drunk state (sober, tipsy, drunk, smashed) of the player.
DrunkenState GetDrunkenstate() const
{
    return GetDrunkenstateByValue(m_drunk);
}

uint32 GetGuildId() const
{
    return GetUInt32Value(PLAYER_GUILDID);
}

Guild* GetGuild() const;

static void SendPetLevelUp(Player* player, uint32 petGuid, uint32 petEntry, uint8 level);

// ... entire rest of part2 ...
#endif
