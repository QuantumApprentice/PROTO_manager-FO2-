#pragma once
// #include "town_map_tiles.h"
// #include "Edit_TILES_LST.h"

struct proto_info {
    char* name;
    char* description;
    int material_id;
    int pro_tile;
};

struct tile_proto {
    uint32_t ObjectID;
    uint32_t TextID;
    uint32_t FrmID;
    uint32_t Light_Radius;
    uint32_t Light_Intensity;
    uint32_t Flags;
    uint32_t MaterialID;
};

int get_material_id();
// void export_PRO_tiles_POPUP(user_info* usr_nfo, tt_arr_handle* handle, export_state* state, bool auto_export);
// bool export_single_tile_PRO(char* game_path, tt_arr* tile, proto_info* info);
// void export_tiles_POPUPS(export_state* state, char* FObuff);
// bool load_PRO_tiles_LST(user_info* usr_nfo, export_state* state);
// bool load_PRO_tiles_MSG(user_info* usr_nfo, export_state* state);

//TODO: clean this up
// bool _append_TMAP_PRO_tiles_LST(user_info* usr_nfo, tt_arr_handle* head);
// bool _append_PRO_tile_MSG(user_info* usr_nfo, tt_arr_handle* handle, const char* language);

// char* input_name();
// char* input_desc();

enum object_types
{
    // The PID is a fundamental type used in the MAP file.
    // It is an identifier for describing objects.
    // It consists of a 4 byte integer of the form:
    //      0xaa00bbbb.
    // The byte aa is the type of the object,
    // while the 2 bytes bbbb are the id of the object.
    // The id is typically an index into a LST file.
    // Valid types include:
    OBJ_ITEM     = 0x00,
    OBJ_CRITTER  = 0x01,
    OBJ_SCENERY  = 0x02,
    OBJ_WALL     = 0x03,
    OBJ_TILE     = 0x04,
    OBJ_MISC     = 0x05,
    OBJ_INTRFACE = 0x06,
    OBJ_INVEN    = 0x07,
    OBJ_HEAD     = 0x08,
    OBJ_BG       = 0x09
};



// source: https://github.com/fallout2-ce/fallout2-ce/blob/main/src/proto_types.h#L24-L43
enum {
    ITEM_TYPE_ARMOR,
    ITEM_TYPE_CONTAINER,
    ITEM_TYPE_DRUG,
    ITEM_TYPE_WEAPON,
    ITEM_TYPE_AMMO,
    ITEM_TYPE_MISC,
    ITEM_TYPE_KEY,
    ITEM_TYPE_COUNT,
};

enum {
    SCENERY_TYPE_DOOR,
    SCENERY_TYPE_STAIRS,
    SCENERY_TYPE_ELEVATOR,
    SCENERY_TYPE_LADDER_UP,
    SCENERY_TYPE_LADDER_DOWN,
    SCENERY_TYPE_GENERIC,
    SCENERY_TYPE_COUNT,
};
#define FIRST_EXIT_GRID_PID 0x5000010
#define LAST_EXIT_GRID_PID 0x5000017
// source: https://github.com/fallout2-ce/fallout2-ce/blob/83ae83a59ebe221e0b477e1952720722a99860b5/src/proto_types.h#L253
enum {
    // obj->pid >= 0x5000010 && obj->pid <= 0x5000017
    // source: https://github.com/alexbatalov/fallout2-re/blob/b135fc46ef40c4aecd156f3cebcf88ec531bb8ac/src/game/proto.c#L495
    // QTODO: not sure of the directions for now
    //        also not sure if the directions are used at all for any reason
    //        but maybe eventually I'll label these instead
    EXIT_GRID_1 = 0x10,
    EXIT_GRID_2 = 0x11,
    EXIT_GRID_3 = 0x12,
    EXIT_GRID_4 = 0x13,
    EXIT_GRID_5 = 0x14,
    EXIT_GRID_6 = 0x15,
    EXIT_GRID_7 = 0x16,
    EXIT_GRID_8 = 0x17
};

// source: https://github.com/fallout2-ce/fallout2-ce/blob/main/src/proto_types.h#L208-L462
typedef enum ProtoFlags {
    PROTO_FLAG_FLAT           = 0x08,
    PROTO_FLAG_NO_BLOCK       = 0x10,
    PROTO_FLAG_MULTIHEX       = 0x800,
    PROTO_FLAG_NO_HIGHLIGHT   = 0x1000,
    PROTO_FLAG_TRANS_RED      = 0x4000,
    PROTO_FLAG_TRANS_NONE     = 0x8000,
    PROTO_FLAG_TRANS_WALL     = 0x10000,
    PROTO_FLAG_TRANS_GLASS    = 0x20000,
    PROTO_FLAG_TRANS_STEAM    = 0x40000,
    PROTO_FLAG_TRANS_ENERGY   = 0x80000,
    PROTO_FLAG_WALL_TRANS_END = 0x10000000,
    PROTO_FLAG_LIGHT_THRU     = 0x20000000,
    PROTO_FLAG_SHOOT_THRU     = 0x80000000,
} ProtoFlags;

typedef enum ItemProtoExtendedFlags {
    // NOTE: `extendedFlags` packs non-boolean weapon data into the low
    // nibbles (`0x0F` and `0xF0`) for attack mode metadata.

    PROTO_EXT_FLAG_BIG_GUN       = 0x0100,
    PROTO_EXT_FLAG_IS_TWO_HANDED = 0x0200,
    // PROTO_EXT_FLAG_ENERGY        = 0x0400, // Sfall
    PROTO_EXT_FLAG_CAN_USE       = 0x0800,
    PROTO_EXT_FLAG_CAN_USE_ON    = 0x1000,
    PROTO_EXT_FLAG_LOOK          = 0x2000, // never checked, AFAICT
    PROTO_EXT_FLAG_CAN_TALK_TO   = 0x4000,
    PROTO_EXT_FLAG_CAN_PICK_UP   = 0x8000,

    // This flag is used on weapons to indicate that's an natural (integral)
    // part of it's owner, for example Claw, or Robot's Rocket Launcher. Items
    // with this flag on do count toward total weight and cannot be dropped.
    // Also used with scenery.
    PROTO_EXT_FLAG_HIDDEN        = 0x08000000,

    // Scenery using this flag plays the ground-level magic hands animation.
    PROTO_EXT_FLAG_MAGIC_HANDS_GROUND = 0x0001,

    // Wall/scenery corner orientation flags, used for lighting and visibility checks
    PROTO_EXT_FLAG_NORTH_CORNER  = 0x10000000,
    PROTO_EXT_FLAG_SOUTH_CORNER  = 0x20000000,
    PROTO_EXT_FLAG_EAST_CORNER   = 0x40000000,
    PROTO_EXT_FLAG_WEST_CORNER   = 0x80000000,
} ItemProtoExtendedFlags;

typedef struct {
    int armorClass;               // d.ac
    int damageResistance[7];      // d.dam_resist
    int damageThreshold[7];       // d.dam_thresh
    int perk;                     // d.perk
    int maleFid;                  // d.male_fid
    int femaleFid;                // d.female_fid
} ProtoItemArmorData;

typedef struct {
    int maxSize;                  // d.max_size
    int openFlags;                // d.open_flags
} ProtoItemContainerData;

typedef struct {
    int stat[3];                  // d.stat
    int amount[3];                // d.amount
    int duration1;                // d.duration1
    int amount1[3];               // d.amount1
    int duration2;                // d.duration2
    int amount2[3];               // d.amount2
    int addictionChance;          // d.addiction_chance
    int withdrawalEffect;         // d.withdrawal_effect
    int withdrawalOnset;          // d.withdrawal_onset
} ProtoItemDrugData;

typedef struct {
    int animationCode;            // d.animation_code
    int minDamage;                // d.min_damage
    int maxDamage;                // d.max_damage
    int damageType;               // d.dt
    int maxRange1;                // d.max_range1
    int maxRange2;                // d.max_range2
    int projectilePid;            // d.proj_pid
    int minStrength;              // d.min_st
    int actionPointCost1;         // d.mp_cost1
    int actionPointCost2;         // d.mp_cost2
    int criticalFailureType;      // d.crit_fail_table
    int perk;                     // d.perk
    int rounds;                   // d.rounds
    int caliber;                  // d.caliber
    int ammoTypePid;              // d.ammo_type_pid
    int ammoCapacity;             // d.max_ammo
    unsigned char soundCode;      // d.sound_id
} ProtoItemWeaponData;

typedef struct {
    int caliber;                  // d.caliber
    int quantity;                 // d.quantity
    int armorClassModifier;       // d.ac_adjust
    int damageResistanceModifier; // d.dr_adjust
    int damageMultiplier;         // d.dam_mult
    int damageDivisor;            // d.dam_div
} ProtoItemAmmoData;

typedef struct {
    int powerTypePid;             // d.power_type_pid
    int powerType;                // d.power_type
    int charges;                  // d.charges
} ProtoItemMiscData;

typedef struct {
    int keyCode;                  // d.key_code
} ProtoItemKeyData;

typedef struct ItemProtoData {
    union {
        struct {
            int field_0;
            int field_4;
            int field_8; // max charges
            int field_C;
            int field_10;
            int field_14;
            int field_18;
        } unknown;
        ProtoItemArmorData armor;
        ProtoItemContainerData container;
        ProtoItemDrugData drug;
        ProtoItemWeaponData weapon;
        ProtoItemAmmoData ammo;
        ProtoItemMiscData misc;
        ProtoItemKeyData key;
    };
} ItemProtoData;

typedef struct ItemProto {
    int pid;                    // pid
    int messageId;              // message_num
    int fid;                    // fid
    int lightDistance;          // light_distance
    int lightIntensity;         // light_intensity
    int flags;                  // flags
    int extendedFlags;          // flags_ext
    int sid;                    // sid
    int type;                   // type
    ItemProtoData data;         // d
    int material;               // material
    int size;                   // size
    int weight;                 // weight
    int cost;                   // cost
    int inventoryFid;           // inv_fid
    unsigned char soundId;
} ItemProto;

typedef struct CritterProtoData {
    int flags;                  // d.flags
    int baseStats[35];          // d.stat_base
    int bonusStats[35];         // d.stat_bonus
    int skills[18];             // d.stat_points
    int bodyType;               // d.body
    int experience;
    int killType;
    // Looks like this is the "native" damage type when critter is unarmed.
    int damageType;
} CritterProtoData;

typedef struct CritterProto {
    int pid;                    // pid
    int messageId;              // message_num
    int fid;                    // fid
    int lightDistance;          // light_distance
    int lightIntensity;         // light_intensity
    int flags;                  // flags
    int extendedFlags;          // flags_ext
    int sid;                    // sid
    CritterProtoData data;      // d
    int headFid;                // head_fid
    int aiPacket;               // ai_packet
    int team;                   // team_num
} CritterProto;

typedef struct {
    int openFlags;              // d.open_flags
    int keyCode;                // d.key_code
} SceneryProtoDoorData;

typedef struct {
    int destinationBuiltTile;   // d.lower_tile
    int destinationMap;         // d.upper_tile
} SceneryProtoStairsData;

typedef struct {
    int type;
    int level;
} SceneryProtoElevatorData;

typedef struct {
    int destinationMap;         // destination map
} SceneryProtoLadderData;

typedef struct {
    int genericFlags;
} SceneryProtoGenericData;

typedef struct SceneryProtoData {
    union {
        SceneryProtoDoorData door;
        SceneryProtoStairsData stairs;
        SceneryProtoElevatorData elevator;
        SceneryProtoLadderData ladder;
        SceneryProtoGenericData generic;
    };
} SceneryProtoData;

typedef struct SceneryProto {
    int pid;                    // id
    int messageId;              // message_num
    int fid;                    // fid
    int lightDistance;          // light_distance
    int lightIntensity;         // light_intensity
    int flags;                  // flags
    int extendedFlags;          // flags_ext
    int sid;                    // sid
    int type;                   // type
    SceneryProtoData data;
    int material;               // material
    int field_30;               //
    unsigned char soundId;
} SceneryProto;

typedef struct WallProto {
    int pid;                    // id
    int messageId;              // message_num
    int fid;                    // fid
    int lightDistance;          // light_distance
    int lightIntensity;         // light_intensity
    int flags;                  // flags
    int extendedFlags;          // flags_ext
    int sid;                    // sid
    int material;               // material
} WallProto;

typedef struct TileProto {
    int pid;                    // id
    int messageId;              // message_num
    int fid;                    // fid
    int flags;                  // flags
    int extendedFlags;          // flags_ext
    int sid;                    // sid
    int material;               // material
} TileProto;

typedef struct MiscProto {
    int pid;                    // id
    int messageId;              // message_num
    int fid;                    // fid
    int lightDistance;          // light_distance
    int lightIntensity;         // light_intensity
    int flags;                  // flags
    int extendedFlags;          // flags_ext
} MiscProto;

typedef union Proto {
    struct {
        int pid;                // pid
        int messageId;          // message_num
        int fid;                // fid

        // TODO: Move to NonTile props?
        int lightDistance;
        int lightIntensity;
        int flags;
        int extendedFlags;
        int sid;
    };
    ItemProto item;
    CritterProto critter;
    SceneryProto scenery;
    WallProto wall;
    TileProto tile;
    MiscProto misc;
} Proto;

Proto* flip_proto(uint8_t* proto_data, int size, bool* flipped);
int get_obj_extra_size(Proto* proto);
