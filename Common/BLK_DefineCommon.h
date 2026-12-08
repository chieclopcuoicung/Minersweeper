#ifndef __BLK_DEFINECOMMON_H__
#define __BLK_DEFINECOMMON_H__

// Result codes authentication
enum APIE_AuthResult {
    AUTH_SUCCESS = 0,
    AUTH_FAILED_INVALID_CREDENTIALS,
    AUTH_FAILED_USERNAME_EXISTS,
    AUTH_FAILED_INTERNAL_ERROR
};

enum class GameState {
    NotStarted,
    Running,
    Paused,
    Lose,
    Win
};

enum APIE_RoomAction {
    ROOM_NONE = 0,
    ROOM_CREATED,
    ROOM_PEER_LEFT,
    ROOM_PLAYER_READY,
    ROOM_PLAYER_UNREADY,
    ROOM_GAME_START,
    ROOM_OPEN_CELL,
    ROOM_TOGGLE_FLAG,
    ROOM_PROGRESS_UPDATE,
    ROOM_HIT_MINE,
    ROOM_MINE_PENALTY,
    ROOM_WIN,
    ROOM_DEBUG_MINES,
    ROOM_GIVE_UP
};

enum APIE_GameMode {
    GAME_MODE_NONE = 0,
    GAME_MODE_RACE,
    GAME_MODE_TURN_BASED,
    GAME_MODE_TERRITORY,
    GAME_MODE_VERSUS
};

enum APIE_ActionTarget {
    TARGET_SELF = 0,
    TARGET_ENEMY
};

enum APIE_BotDifficulty {
    BOT_EASY = 0,
    BOT_MEDIUM,
    BOT_HARD
};

#endif // __BLK_DEFINECOMMON_H__