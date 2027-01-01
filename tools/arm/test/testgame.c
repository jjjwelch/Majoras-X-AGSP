/* testgame.c -- the game's side of the test build (see testsdl.c):
 *   SB_ENTR=0x..[,0x..]  straight into those entrances, SB_STAY=n ticks in each (default: the last one for ever); SB_FORM=n: 0 fierce deity, 1 goron, 2 zora,
 *                        3 deku, 4 himself; SB_DAY=1..3; SB_TIME=0x8000: noon; SB_CS=0xFFF0: that cutscene
 *   SB_TOUR=a:b          the entrance table's scenes a to b (ENTR_SCENE_...), each from its first way in, for SB_STAY ticks, and a picture at the end of each
 *   SB_POS="x y z yaw"   Link is put there, SB_AT ticks after he came (default 20)
 *   SB_CLEFT=n           that item is on C-left from the start;  SB_TELOP=1: in by way of "Dawn of the First Day"
 *   SB_PICK="x y"        what is drawn there (0..1) goes into mm.log, when a picture is taken (SB_TOUR)
 *   SB_ITEM=n            that item is given */
#include <libultraship/libultra.h>
#include "global.h"
#include "2s2h/GameInteractor/GameInteractor.h"
#include "overlays/gamestates/ovl_daytelop/z_daytelop.h"
extern int gTestSwaps;
extern GameState *gGameState;
extern PlayState *gPlayState;
void Graph_ProcessGfxCommands(Gfx *commands);
void Sram_InitDebugSave(void);
static int env(const char *n, int def) { const char *p = getenv(n); return p ? (int)strtol(p, 0, 0) : def; }

extern SceneEntranceTableEntry sSceneEntranceTable[];

static void go(int entrance)
{
    int i;

    gSaveContext.fileNum = 0xFF;
    gSaveContext.save.playerForm = env("SB_FORM", PLAYER_FORM_HUMAN);
    Sram_InitDebugSave();
    for (i = 0; i < ARRAY_COUNT(gSaveContext.eventInf); i++) gSaveContext.eventInf[i] = 0;
    for (i = 0; i < ARRAY_COUNT(gSaveContext.cycleSceneFlags); i++) memset(&gSaveContext.cycleSceneFlags[i], 0, sizeof(gSaveContext.cycleSceneFlags[i]));
    GameInteractor_ExecuteOnSaveLoad(gSaveContext.fileNum);
    CLEAR_EVENTINF(EVENTINF_TRIGGER_DAYTELOP);
    gSaveContext.save.equippedMask = PLAYER_MASK_NONE;
    gSaveContext.save.playerForm = env("SB_FORM", PLAYER_FORM_HUMAN);
    gSaveContext.save.cutsceneIndex = env("SB_CS", 0);
    gSaveContext.nextCutsceneIndex = 0xFFEF;
    gSaveContext.gameMode = GAMEMODE_NORMAL;
    gSaveContext.save.day = env("SB_DAY", 1);
    gSaveContext.save.time = env("SB_TIME", CLOCK_TIME(12, 0));
    gSaveContext.save.isNight = gSaveContext.save.time > CLOCK_TIME(18, 0) || gSaveContext.save.time < CLOCK_TIME(6, 0);
    for (i = 0; i < ARRAY_COUNT(gSaveContext.buttonStatus); i++) gSaveContext.buttonStatus[i] = BTN_ENABLED;
    gSaveContext.hudVisibilityForceButtonAlphasByStatus = false;
    gSaveContext.nextHudVisibility = gSaveContext.hudVisibility = HUD_VISIBILITY_IDLE;
    gSaveContext.hudVisibilityTimer = 0;
    gSaveContext.save.entrance = entrance;
    gSaveContext.respawn[RESPAWN_MODE_DOWN].entrance = 0xFFFF;
    gSaveContext.seqId = NA_BGM_DISABLED;
    gSaveContext.ambienceId = AMBIENCE_ID_DISABLED;
    gSaveContext.showTitleCard = true;
    gSaveContext.respawnFlag = 0;
    gSaveContext.respawn[RESPAWN_MODE_GORON].entrance = gSaveContext.respawn[RESPAWN_MODE_ZORA].entrance = 0xFF;
    gSaveContext.respawn[RESPAWN_MODE_DEKU].entrance = gSaveContext.respawn[RESPAWN_MODE_HUMAN].entrance = 0xFF;
    gWeatherMode = WEATHER_MODE_CLEAR;
    STOP_GAMESTATE(gGameState);
    SET_NEXT_GAMESTATE(gGameState, Play_Init, sizeof(PlayState));
    if (getenv("SB_CLEFT")) { const int it = env("SB_CLEFT", 0); gSaveContext.save.saveInfo.equips.buttonItems[0][EQUIP_SLOT_C_LEFT] = it; gSaveContext.save.saveInfo.equips.cButtonSlots[0][EQUIP_SLOT_C_LEFT] = it; }
    if (getenv("SB_TELOP")) { gSaveContext.save.day = env("SB_DAY", 1); gSaveContext.save.time = CLOCK_TIME(6, 0); SET_NEXT_GAMESTATE(gGameState, DayTelop_Init, sizeof(DayTelopState)); }
    printf("TEST: entrance %x at %d\n", entrance, gTestSwaps);
}

void T_process(Gfx *commands)
{
    static int ticks, at, n;
    const char *p = getenv("SB_ENTR"), *q;
    int i;
    extern int gTestShoot;
    extern char gTestName[64];
    static int scene = -1, to;

    ticks++;
    if (getenv("SB_TOUR") && ticks >= 3 && (n == 0 || ticks - at >= env("SB_STAY", 60)))
    {
        if (scene < 0 && sscanf(getenv("SB_TOUR"), "%d:%d", &scene, &to) == 2) scene--;
        for (scene++; scene <= to; scene++)
        {
            if (scene < ENTR_SCENE_MAX && sSceneEntranceTable[scene].table != NULL) break;
        }
        if (scene > to) { extern void arm_exit_now(void); printf("TEST: all scenes seen\n"); arm_exit_now(); }
        printf("TEST: scene %d\n", scene);
        go(scene << 9 | env("SB_SPAWN", 0) << 4);
        at = ticks;
        n++;
    }
    if (scene >= 0 && ticks - at == env("SB_STAY", 60) - 6) { snprintf(gTestName, sizeof(gTestName), "_s%03d", scene); gTestShoot = gTestSwaps + 6; }
    {
        extern int gGfxPick;
        extern void gfx_pick(float x, float y, const char *(*named)(const void *));
        extern const char *T_named(const void *);
        float x, y;

        if (getenv("SB_PICK") && sscanf(getenv("SB_PICK"), "%f %f", &x, &y) == 2)
        {
            if (scene >= 0 && ticks - at == env("SB_STAY", 60) - 3) gfx_pick(x, y, T_named);
            gGfxPick = 1;
        }
    }
    if (p && ticks >= 3 && (n == 0 || (getenv("SB_STAY") && ticks - at >= env("SB_STAY", 60))))
    {
        for (q = p, i = 0; q && i < n; i++) q = strchr(q, ',') ? strchr(q, ',') + 1 : NULL;
        if (q) { go((int)strtol(q, 0, 0)); at = ticks; n++; }
        else if (getenv("SB_STAY")) { extern void arm_exit_now(void); printf("TEST: all entrances seen\n"); arm_exit_now(); }
    }
    if (n && gPlayState && gGameState == &gPlayState->state)
    {
        Player *pl = GET_PLAYER(gPlayState);
        float x, y, z, a;

        if ((q = getenv("SB_POS")) && pl && ticks - at == env("SB_AT", 20) && sscanf(q, "%f %f %f %f", &x, &y, &z, &a) == 4)
        {
            pl->actor.world.pos.x = pl->actor.home.pos.x = pl->actor.prevPos.x = x;
            pl->actor.world.pos.y = pl->actor.home.pos.y = pl->actor.prevPos.y = y;
            pl->actor.world.pos.z = pl->actor.home.pos.z = pl->actor.prevPos.z = z;
            pl->actor.shape.rot.y = pl->actor.world.rot.y = (s16)(a * 65536.0f / 360.0f);
        }
        if (getenv("SB_ITEM") && ticks - at == 25) Item_Give(gPlayState, env("SB_ITEM", 0));
    }
    Graph_ProcessGfxCommands(commands);
}
