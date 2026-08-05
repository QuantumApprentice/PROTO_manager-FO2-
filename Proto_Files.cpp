//Town-map tiles apparently need matching proto (.pro) files
//in order to be added to the mapper correctly.
//The mapper has a built-in function that can be used to add
//proto files, but configuration and setting up directory
//structure to match what the mapper needs is a PITA.

//Need to add entries to:
//data/proto/tiles/TILES.LST            //proto version
//data/text/english/game/pro_tile.msg   //alternates for other languages?

//https://www.nma-fallout.com/threads/using-the-bis-mapper-to-edit-create-a-new-proto.220548/#post-4471019
//https://falloutmods.fandom.com/wiki/Making_prototypes
//https://falloutmods.fandom.com/wiki/PRO_File_Format
//https://jansimek.github.io/fallout2-modding/formats/pro/
//https://github.com/rotators/fallout2-docs/blob/master/content/pages/pro.md
//https://fodev.net/files/fo2/pro.html
//Mapper produces interim text files to produce proto files:
/*      //example//
pid: 67111980 00003116      //proto ID number?  //line number in TILES.LST art file //check hex trick used to produce proto id from line number
name: abc                   //name (not required?)
message_num: 311600         //key/value pair in pro_tile.msg (Fallout 2/data/text/english/game/pro/proto_tile.msg)
fid: 67111979 test013       //fid == art id? has name of file
flags: 0                    //unkown?
flags_ext: 0                //unkown?
material: Glass             //material type == enum
*/

// https://www.nma-fallout.com/threads/i-made-a-pro-file-editor.222442/
// tile proto file contents:
/*
0x0000  4bytes  ObjectType & ObjectID
0x0004  4bytes  TextID
0x0008  4bytes  FrmType & FrmID
0x000C  4bytes  Light radius
0x0010  4bytes  Light intensity
0x0014  4bytes  Flags
0x0018  4bytes  MaterialID
*/

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Proto_Files.h"
#include "io_Platform.h"
#include "B_Endian/B_Endian.h"

enum material {
    Glass   = 0,
    Metal   = 1,
    Plastic = 2,
    Wood    = 3,
    Dirt    = 4,
    Stone   = 5,
    Cement  = 6,
    Leather = 7
};

#define DESC_SIZE    (512)
#define NAME_SIZE    (32)

int swap_32_adv(uint8_t* data, int size, int* offset)
{
    if ((*offset)+4 > size) {
        //TODO: delete this error printf?
        // printf("ERROR: reached end of data during swap_32_adv\n");
        return -1;
    }

    uint8_t*  in  = &data[*offset];
    uint32_t* out = (uint32_t*)&data[*offset];
    *out = (in[3] <<  0)
         | (in[2] <<  8)
         | (in[1] << 16)
         | (in[0] << 24);

    *offset += sizeof(uint32_t);

    return 0;
}

Proto* flip_proto(uint8_t* proto_data, int size, bool* flipped)
{
    if (*flipped == true) {
        return (Proto*)proto_data;
    }
    int offset = 0;
    int check  = 0;
    while (check == 0) {
        check = swap_32_adv(proto_data, size, &offset);
    }

    *flipped = true;
    return (Proto*)proto_data;
}

// Checks proto.pid for type and subtype (pid index for MISC)
// returns remaining size offset for use when iterating objects
// in map files
int get_obj_extra_size(Proto* proto)
{
    int extra_size = 0;
    int pro_idx    = 0;
    int subtype    = -1;
    int pid        = proto->pid;
    int pro_type   = proto->pid >> 24;
    switch (pro_type)
    {
    case OBJ_ITEM:
        subtype = proto->item.type;
        switch (subtype)
        {
        case ITEM_TYPE_ARMOR    :
        case ITEM_TYPE_CONTAINER:
        case ITEM_TYPE_DRUG     :
            //extra_size += 0;
            break;
        case ITEM_TYPE_WEAPON   :
            extra_size += 8;
            break;
        case ITEM_TYPE_AMMO     :
        case ITEM_TYPE_MISC     :
        case ITEM_TYPE_KEY      :
            extra_size += 4;
            break;
        default:
            printf("ERROR: Unable to parse ITEM proto: %d type: \n", pid, subtype);
            break;
        }
        break;
    case OBJ_CRITTER:
        extra_size += 44;
        break;
    case OBJ_SCENERY:
        subtype = proto->scenery.type;
        switch (subtype) {
            case SCENERY_TYPE_DOOR:
                extra_size += 4;
                break;
            case SCENERY_TYPE_STAIRS:
            case SCENERY_TYPE_ELEVATOR:
            case SCENERY_TYPE_LADDER_UP:
                //QTODO: currently only FO2 supported for Ladder Up and Ladder Down
            case SCENERY_TYPE_LADDER_DOWN:
                //QTODO: currently only FO2 supported for Ladder Up and Ladder Down
                extra_size += 8;
                break;
            case SCENERY_TYPE_GENERIC:
                //extra_size += 0;
                break;
        default:
            printf("ERROR: Unable to parse SCENERY proto: %d type: \n", pid, subtype);
            break;
        }
        break;
    case OBJ_WALL:
        break;
    case OBJ_TILE:
        break;
    case OBJ_MISC:
        pro_idx = pid & 0x00FFFFFF;
        switch (pro_idx) {
            case EXIT_GRID_1:
            case EXIT_GRID_2:
            case EXIT_GRID_3:
            case EXIT_GRID_4:
            case EXIT_GRID_5:
            case EXIT_GRID_6:
            case EXIT_GRID_7:
            case EXIT_GRID_8:
                extra_size += 16;
            break;
        default:
            printf("ERROR: Unable to parse MISC proto: %d index: %d(0x%08xd) type: %d\n", pid, pro_idx, pro_idx, pro_type);
            break;
        }
        break;
    case OBJ_INTRFACE:
        switch (subtype) {
        case 'NONE':    //not sure what these are yet
            break;
        default:
            printf("ERROR: Unable to parse proto: %d type: \n", pid, subtype);
            break;
        }
        break;
    case OBJ_INVEN:
        switch (subtype) {
        case 'NONE':    //not sure what these are yet
            break;
        default:
            printf("ERROR: Unable to parse proto: %d type: \n", pid, subtype);
            break;
        }
        break;
    case OBJ_HEAD:
        switch (subtype) {
        case 'NONE':    //not sure what these are yet
            break;
        default:
            printf("ERROR: Unable to parse proto: %d type: \n", pid, subtype);
            break;
        }
        break;
    case OBJ_BG:
        switch (subtype) {
        case 'NONE':    //not sure what these are yet
            break;
        default:
            printf("ERROR: Unable to parse proto: %d type: \n", pid, subtype);
            break;
        }
        break;

    default:
        printf("ERROR: Unable to find type - proto: %d (0x%0xd)\n", pid, pid);
        break;
    }

    return extra_size;
}

uint8_t* load_proto_file(char* file_name)
{
    return nullptr;
}




// checks msg {key} against proto id
// returns length of line if match found
// returns 0 if no match
int _check_MSG_line(char* msg_txt, int id)
{
    char* msg_ptr;
    char id_char[11];   //an id for a game msg file shouldn't be more than 10 characters since its the proto_id*100, and the proto_id can't be more than 8 characters to fit in dos filename format
    int i = 0;
    if (msg_txt[i] != '{') {
        return 0;
    }
    msg_ptr = &msg_txt[++i];
    int id_size = i;
    while (msg_txt[i] != '}')
    {
        i++;
    }
    id_size = i - id_size;

    memcpy(id_char, msg_ptr, id_size);
    id_char[id_size] = '\0';
    while (msg_txt[i] != '\n' && msg_txt[i++] != '\0');

    int val = atoi(id_char);
    if (id == val) {
        return i;
    }
    return 0;
}
//TODO: delete
char* check_MSG_line(char* msg_txt, int id)
{
    // int msg_len = strlen(msg_txt);
    char* msg_ptr;
    char id_char[11];   //an id for a game msg file shouldn't be more than 10 characters since its the proto_id*100, and the proto_id can't be more than 8 characters to fit in dos filename format

    for (int i = 0; msg_txt[i] != '\n' && msg_txt[i] != '\0'; i++)
    {
        if (msg_txt[i] != '{') {
            continue;
        }
        msg_ptr = &msg_txt[i+1];

        int id_size = i;
        while (msg_txt[i] != '}')
        {
            i++;
        }
        id_size = i - id_size-1;

        memcpy(id_char, msg_ptr, id_size);
        id_char[id_size] = '\0';
        while (msg_txt[i] != '\n' && msg_txt[i++] != '\0');

        int val = atoi(id_char);
        if (id == val) {
            msg_ptr = &msg_txt[i];
            return msg_ptr;
        } else {
            return NULL;
        }
    }

    return NULL;
}

char* _make_PRO_tile_MSG(proto_info* info, int pro_id, char* old_PRO_MSG)
{
    int old_msg_len = strlen(old_PRO_MSG);
    int src_msg_id  = pro_id * 100;         //message id {key} is the proto id * 100
    int src_dsc_id  = src_msg_id + 1;       //message description {key} is the message id + 1

    int offset_start;
    int offset_end;
    for (int i = 0; i < old_msg_len; i++)
    {
        if (old_PRO_MSG[i] == '{') {
            int offset = _check_MSG_line(&old_PRO_MSG[i], src_msg_id);

            if (offset) {
                offset_start = i;
                i = offset + 1;
                // char* debug = &old_PRO_MSG[i];
                offset = _check_MSG_line(&old_PRO_MSG[i], src_dsc_id);
                if (offset) {
                    offset_end = i + offset;    //+1? or not? TODO: maybe add 1 here and check if == to old_PRO_MSG_len?
                }
                break;
            }
        }
        while (old_PRO_MSG[i] != '\n' && old_PRO_MSG[i++] != '\0');
    }


    char msg_line[DESC_SIZE+NAME_SIZE+6];       // +6 for the extra curly braces '{' & '}'
    snprintf(msg_line, DESC_SIZE+NAME_SIZE+6,
            "{%d}{}{%s}\r\n{%d}{}{%s}\r\n",
            src_msg_id, info->name,
            src_dsc_id, info->description);


    int new_msg_len = old_msg_len + strlen(msg_line);
    char* new_PRO_tile_MSG = (char*)malloc(new_msg_len);

    if (offset_start) {
        old_PRO_MSG[offset_start] = '\0';
        // char* debug = &old_PRO_MSG[offset_start-5];
        if (old_msg_len - offset_end < 4) {
            snprintf(new_PRO_tile_MSG, new_msg_len, "%s%s", old_PRO_MSG, msg_line);
        } else {
            snprintf(new_PRO_tile_MSG, new_msg_len, "%s%s%s", old_PRO_MSG, msg_line, &old_PRO_MSG[offset_end+1]);
        }
    } else {
        if (offset_end) {
            snprintf(new_PRO_tile_MSG, new_msg_len, "%s%s", msg_line, &old_PRO_MSG[offset_end+1]);
        } else {
            snprintf(new_PRO_tile_MSG, new_msg_len, "%s%s", old_PRO_MSG, msg_line);
        }
    }
    new_PRO_tile_MSG[new_msg_len] = '\0';

    return new_PRO_tile_MSG;
}
//TODO: delete
char* make_PRO_tile_MSG(proto_info* info, int pro_id)
{
    char* msg_line = (char*)malloc(DESC_SIZE+NAME_SIZE);
    if (msg_line == NULL) {
        //TODO: log to file
        // set_popup_warning(   //this is imgui stuff
        //     "[ERROR] make_PRO_tile_MSG()\n"
        //     "Unable to allocate enough memory for msg_line\n"
        // );
        printf("Error: make_PRO_tile_MSG() allocate memory for msg_line failed: %d\n", __LINE__);
        return nullptr;
    }

    snprintf(msg_line, DESC_SIZE+NAME_SIZE,
            "{%d}{}{%s}\r\n{%d}{}{%s}\r\n",
            pro_id*100,   info->name,
            pro_id*100+1, info->description);

    return msg_line;
}

//append new protos to list in memory
char* append_PRO_tile_MSG_inplace(char* old_PRO_MSG, char* new_PRO_MSG)
{
    //TODO: make a function that searches old_PRO_MSG
    //      for matching entries so those can be replaced
    //      instead of just appending anything
    // char* new_PRO_MSG = check_PRO_MSG_names(old_PRO_MSG, head);
    if (new_PRO_MSG == nullptr) {
        return old_PRO_MSG;
    }

    //append new list_of_tiles to the end of original list
    //in a new buffer large enough to fit both
    int old_LST_size    = strlen(old_PRO_MSG);
    int new_LST_size    = strlen(new_PRO_MSG);
    int final_size      = old_LST_size+new_LST_size+1;   //+1 for null char
    char* final_PRO_LST = (char*)malloc(final_size);
    snprintf(final_PRO_LST, final_size, "%s%s", old_PRO_MSG, new_PRO_MSG);

    return final_PRO_LST;
}

char* load_PRO_tiles_MSG(char* default_game_path, char* LST_path, char* language)
{
    snprintf(LST_path, MAX_PATH, "%s/data/text/%s/game/pro_tile.msg", default_game_path, language);
    char* actual_path = io_path_check(LST_path);
    if (actual_path) {
        strncpy(LST_path, actual_path, MAX_PATH);
    }

    char* proto_msg_file = (char*)io_load_txt_file(LST_path);
    if (proto_msg_file == nullptr) {
        //TODO: may want to handle other failures
        //      which would cause io_load_text_file()
        //      to return NULL/nullptr

        printf("Unable to load /proto/tiles/TILES.LST\n");
        return nullptr;
    }

    return proto_msg_file;
}

//backs up file at "path",
//appends "names" to text file at "path"
//TODO: delete (not used anymore?)
bool backup_append_LST(char* path, char* LST_file)
{
    if (io_file_exists(path) == false) {
        return false;
    }
    if (LST_file == nullptr) {
        return false;
    }

    int file_size        = io_file_size(path);
    int string_len       = strlen(LST_file);
    char* buff_tiles_lst = (char*)malloc(file_size + string_len);
    FILE* tiles_lst      = fopen(path, "rb");
    if (tiles_lst == nullptr) {
        //TODO: popup warning?
        //unable to open file for some reason
        return false;
    }

    fread(buff_tiles_lst, file_size, 1, tiles_lst);
    fclose(tiles_lst);

    char* ptr = buff_tiles_lst + file_size;
    memcpy(ptr, LST_file, string_len);

    io_backup_file(path, nullptr);
    tiles_lst = fopen(path, "wb");
    fwrite(buff_tiles_lst, file_size+string_len, 1, tiles_lst);
    fclose(tiles_lst);

    free(buff_tiles_lst);
    return true;
}
