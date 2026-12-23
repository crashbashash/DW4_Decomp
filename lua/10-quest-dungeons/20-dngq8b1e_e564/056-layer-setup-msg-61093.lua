-- start.lua
-- Sets up the stage once its files are loaded: light, players, 18 doors, four floor buttons and the boxes for the
-- difficulty. When the party comes from another dungeon or quest, flags 100 to 299 are cleared first; otherwise doors
-- opened earlier are open again and finished boxes stay away.
local local_0
-- A message about the mood of this dungeon. It is only prepared here, not shown.
mswk61093 = "TALKFONT01/font00/I<10>"
funcStartLayerSet()
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<0.9,1.0,0.9>/V<1.0,0.9,1.0>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.25,0.18,0.25>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
-- 908 is this quest's number. Counter 2 remembers which dungeon or quest flags 100 to 299 belong to.
local local_1 = 908
if be:COUNTERget(2) ~= local_1 then
    be:COUNTERset(2, local_1)
    for flagNo = 100, 299 do
        be:FLGset(flagNo, 0)
    end
    -- Marks a fresh start of the quest. Nothing else in this script reads it.
    g_intro = 1
end
-- The last word is the sign on the closed door. SQ_CLEAR: beat the enemies; SQ_BUTTON: find the button; SQ_BOSS: the
-- boss sign.
be:sd("MODELCTRL", "g_d4door", 0, "GENERATE", "V<-340,40,580>/V<0,0,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 1, "GENERATE", "V<-340,40,420>/V<0,0,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 2, "GENERATE", "V<-120,40,160>/V<0,90,0>/SQ_BOSS")
be:sd("MODELCTRL", "g_d4door", 3, "GENERATE", "V<-40,40,160>/V<0,90,0>/SQ_BOSS")
be:sd("MODELCTRL", "g_d4door", 4, "GENERATE", "V<180,65,260>/V<0,0,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 5, "GENERATE", "V<280,65,160>/V<0,90,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 6, "GENERATE", "V<180,65,60>/V<0,0,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 7, "GENERATE", "V<180,40,380>/V<0,0,0>/SQ_BOSS")
be:sd("MODELCTRL", "g_d4door", 8, "GENERATE", "V<120,40,440>/V<0,90,0>/SQ_BUTTON")
be:sd("MODELCTRL", "g_d4door", 9, "GENERATE", "V<-80,40,440>/V<0,90,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 10, "GENERATE", "V<240,40,440>/V<0,90,0>/SQ_BUTTON")
be:sd("MODELCTRL", "g_d4door", 11, "GENERATE", "V<300,40,260>/V<0,0,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 12, "GENERATE", "V<-440,40,-80>/V<0,90,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 13, "GENERATE", "V<100,40,-300>/V<0,0,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 14, "GENERATE", "V<460,40,-20>/V<0,0,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 15, "GENERATE", "V<360,40,-80>/V<0,90,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 16, "GENERATE", "V<460,40,-140>/V<0,0,0>/SQ_CLEAR")
be:sd("MODELCTRL", "g_d4door", 17, "GENERATE", "V<220,65,-500>/V<0,0,0>/SQ_CLEAR")
-- The four floor buttons that open doors 8 and 10.
be:sd("MODELCTRL", "g_dbutton2", 0, "GENERATE", "V<160,40,420>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton2", 1, "GENERATE", "V<200,40,420>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton2", 2, "GENERATE", "V<160,40,460>/V<0,0,0>")
be:sd("MODELCTRL", "g_dbutton2", 3, "GENERATE", "V<200,40,460>/V<0,0,0>")
-- Box groups 1 to 17, in a version for normal, hard or very hard. Flags 123 to 139 mark the finished ones, which are
-- left out.
if be:SYSgetDifficulty() == 0 then
    for flagNo = 1, 17 do
        if be:FLGisOn(flagNo + 122) ~= 1 then
            be:sd("GENERATER", nil, -1, "START", format("GBOX-E%02d", flagNo))
        end
    end
elseif be:SYSgetDifficulty() == 1 then
    for flagNo = 1, 17 do
        if be:FLGisOn(flagNo + 122) ~= 1 then
            be:sd("GENERATER", nil, -1, "START", format("GBOX-H%02d", flagNo))
        end
    end
elseif be:SYSgetDifficulty() == 2 then
    for flagNo = 1, 17 do
        if be:FLGisOn(flagNo + 122) ~= 1 then
            be:sd("GENERATER", nil, -1, "START", format("GBOX-V%02d", flagNo))
        end
    end
else
    -- The developers' warning that the difficulty is not an expected one; the finished game shows nothing.
    be:MsgBox("エラー：難易度が想定外です。")
end
-- From here on, doors opened earlier are open at once and their invisible walls gone. Flag 100: enemy group 1 is
-- finished.
if be:FLGisOn(100) == 1 then
    be:sd("MODELCTRL", "g_d4door", 0, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
end
-- Flag 101: enemy group 2 is finished.
if be:FLGisOn(101) == 1 then
    be:sd("MODELCTRL", "g_d4door", 1, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
end
-- Flag 105: enemy group 6 is finished, which opened three doors.
if be:FLGisOn(105) == 1 then
    be:sd("MODELCTRL", "g_d4door", 4, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d4door", 5, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d4door", 6, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
end
-- Flag 119: enemy group 20 is finished.
if be:FLGisOn(119) == 1 then
    be:sd("MODELCTRL", "g_d4door", 13, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall14", 0, "OFFHIT")
end
-- Flag 120: enemy group 21 is finished. Until then the areas of groups 12 and 19 open and shut doors 14 and 15 in
-- turn.
if be:FLGisOn(120) == 1 then
    be:sd("MODELCTRL", "g_d4door", 14, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall15", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d4door", 15, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall16", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d4door", 16, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall17", 0, "OFFHIT")
end
-- Flag 122: enemy group 23 is finished.
if be:FLGisOn(122) == 1 then
    be:sd("MODELCTRL", "g_d4door", 17, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall18", 0, "OFFHIT")
end
-- Flag 140: all four buttons were pressed. Doors 8 and 10 are open and the buttons stay on.
if be:FLGisOn(140) == 1 then
    be:sd("MODELCTRL", "g_d4door", 8, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_d4door", 10, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT")
    for flagNo = 0, 3 do
        be:sd("MODELCTRL", "g_dbutton2", flagNo, "SQ_ONLOOP")
    end
else
    -- Not solved yet: as many buttons work as there are players. The others are on from the start and count as
    -- pressed (g_button01 to g_button03).
    be:sd("MODELCTRL", "g_dbutton2", 3, "SQ_POWERON")
    if be:SYSgetPlayerNinzu() >= 2 then
        be:sd("MODELCTRL", "g_dbutton2", 2, "SQ_POWERON")
    else
        be:sd("MODELCTRL", "g_dbutton2", 2, "SQ_ONLOOP")
        g_button03 = 1
    end
    if be:SYSgetPlayerNinzu() >= 3 then
        be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_POWERON")
    else
        be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_ONLOOP")
        g_button02 = 1
    end
    if be:SYSgetPlayerNinzu() >= 4 then
        be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_POWERON")
    else
        be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_ONLOOP")
        g_button01 = 1
    end
end
-- Door 7 is open until matg07.lua shuts it for the fight with group 7. It is shut here only if the buttons are solved
-- but that group is not beaten (flag 106).
if be:FLGisOn(140) ~= 1 or be:FLGisOn(106) == 1 then
    be:sd("MODELCTRL", "g_d4door", 7, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
end
-- Entrance 0 is the usual one: door 2 is open, door 3 shut. Flag 143 off lets matg05.lua swap them once all players
-- are in its area.
if be:PLAYERgetPos() == 0 then
    be:sd("MODELCTRL", "g_d4door", 2, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    be:FLGset(143, 0)
else
    -- Any other entrance: door 3 is open and door 2 shut, as after that swap, so flag 143 is set.
    be:sd("MODELCTRL", "g_d4door", 3, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
    be:FLGset(143, 1)
end
-- Doors 9, 11 and 12 always start open. The areas of enemy groups 9, 13 and 17 shut them for the fight.
be:sd("MODELCTRL", "g_d4door", 9, "SQ_SILENTON", 1)
be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT")
be:sd("MODELCTRL", "g_d4door", 11, "SQ_SILENTON", 1)
be:sd("HITLANDMODEL", "doorwall12", 0, "OFFHIT")
be:sd("MODELCTRL", "g_d4door", 12, "SQ_SILENTON", 1)
be:sd("HITLANDMODEL", "doorwall13", 0, "OFFHIT")
-- The picture starts dark.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
