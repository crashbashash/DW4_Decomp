-- start.lua
-- Runs once the stage's files are loaded: places the players, doors, buttons, damage floors and breakable walls, and
-- restores what the flags remember. Normal and hard are the same; very hard adds doors 8 to 10 and buttons 3 and 4.
-- Flags 100 to 299 are cleared first if counter 2 shows that another dungeon or quest used them last.

-- Messages: the quest's start, its failure, and three for the end: the ghost is shaken off, the offering holds it,
-- the reward waits in the lobby.
mswk61016 = "TALKFONT01/font00/I<0>"
mswk61061 = "TALKFONT01/font00/I<1>"
mswk61062 = "TALKFONT01/font00/I<2>"
mswk61063 = "TALKFONT01/font00/I<3>"
mswk61064 = "TALKFONT01/font00/I<4>"
local local_0
funcStartLayerSet()
-- Light colours of the stage, only if the light setting in the options is not 0.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.0,1.1,1.05>/V<1.0,1.1,1.05>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.2,0.25,0.25>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
-- 903 is this quest's value in counter 2. Another value there means that the quest begins anew.
local local_1 = 903
if be:COUNTERget(2) ~= local_1 then
    be:COUNTERset(2, local_1)
    for flagNo = 100, 299 do
        be:FLGset(flagNo, 0)
    end
    -- Marks that the quest has just begun and its flags were cleared.
    g_intro = 1
end
-- Normal difficulty. The last word of a door is the sign on it: SQ_BOSS boss, SQ_CLEAR beat the enemies, SQ_BUTTON
-- find the button.
if be:SYSgetDifficulty() == 0 then
    be:sd("MODELCTRL", "g_d3door", 0, "GENERATE", "V<100,40,720>/V<0,0,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 1, "GENERATE", "V<140,40,600>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 2, "GENERATE", "V<140,40,240>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 3, "GENERATE", "V<-20,40,20>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 4, "GENERATE", "V<20,40,-280>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 5, "GENERATE", "V<20,40,-480>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 6, "GENERATE", "V<-60,40,-640>/V<0,0,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 7, "GENERATE", "V<100,40,-760>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<160,40,40>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 1, "GENERATE", "V<-135,65,-20>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 2, "GENERATE", "V<-100,40,-620>/V<0,0,0>")
    -- Five damage floors in a row. The script matt01 switches them on, only while flag 121 (the timed way back) is
    -- on.
    be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<140,40,-420>/V<0,-90,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 1, "GENERATE", "V<140,40,-400>/V<0,-90,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 2, "GENERATE", "V<140,40,-380>/V<0,-90,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 3, "GENERATE", "V<140,40,-360>/V<0,-90,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 4, "GENERATE", "V<140,40,-340>/V<0,-90,0>")
    -- Flags 119 and 120: breakable wall 0 or 1 has been destroyed, so it is not put up again.
    if be:FLGisOn(119) ~= 1 then
        be:sd("MODELCTRL", "g_dcellwall", 0, "GENERATE", "V<140,40,280>/V<0,0,0>")
    end
    if be:FLGisOn(120) ~= 1 then
        be:sd("MODELCTRL", "g_dcellwall", 1, "GENERATE", "V<140,40,200>/V<0,0,0>")
    end
    -- Flag 114: button 0 has been hit, so door 2 is open. The invisible wall of a door has the door's number plus
    -- one.
    if be:FLGisOn(114) == 1 then
        be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_SILENTON")
        be:sd("MODELCTRL", "g_d3door", 2, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    else
        be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
    end
    -- Flag 115: button 1 has been hit, so door 3 is open.
    if be:FLGisOn(115) == 1 then
        be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_SILENTON")
        be:sd("MODELCTRL", "g_d3door", 3, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
    else
        be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_POWERON")
    end
    -- Flag 116: button 2 has been hit, which opens door 6. Flag 141: the door has since shut behind the players and
    -- stays shut.
    if be:FLGisOn(116) == 1 then
        be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_SILENTON")
        if be:FLGisOn(141) ~= 1 then
            be:sd("MODELCTRL", "g_d3door", 6, "SQ_SILENTON", 1)
            be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
        end
    else
        be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_POWERON")
    end
    -- Door 0 stands open until it shuts behind the players (flag 138), and again once enemy group 2 is finished (flag
    -- 101).
    if be:FLGisOn(138) ~= 1 or be:FLGisOn(101) == 1 then
        be:sd("MODELCTRL", "g_d3door", 0, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    end
    -- Doors 4 and 5 stand open. Flag 139 or 140 is on only while one of them is shut for the fight with enemy group
    -- 7.
    if be:FLGisOn(139) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 4, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
    end
    if be:FLGisOn(140) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 5, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
    end
    -- Flag 100: enemy group 1 is finished, so door 1 is open.
    if be:FLGisOn(100) == 1 then
        be:sd("MODELCTRL", "g_d3door", 1, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    end
    -- Door 7 is always open at first; it shuts only for the fight with enemy group 11 on the way back.
    be:sd("MODELCTRL", "g_d3door", 7, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
    -- Invisible walls 09 to 11 belong to doors 8 to 10, which are there only on very hard, so they are taken away.
    be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
    be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT")
    be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT")
-- Hard: the same as normal, line for line.
elseif be:SYSgetDifficulty() == 1 then
    be:sd("MODELCTRL", "g_d3door", 0, "GENERATE", "V<100,40,720>/V<0,0,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 1, "GENERATE", "V<140,40,600>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 2, "GENERATE", "V<140,40,240>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 3, "GENERATE", "V<-20,40,20>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 4, "GENERATE", "V<20,40,-280>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 5, "GENERATE", "V<20,40,-480>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 6, "GENERATE", "V<-60,40,-640>/V<0,0,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 7, "GENERATE", "V<100,40,-760>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<160,40,40>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 1, "GENERATE", "V<-135,65,-20>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 2, "GENERATE", "V<-100,40,-620>/V<0,0,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<140,40,-420>/V<0,-90,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 1, "GENERATE", "V<140,40,-400>/V<0,-90,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 2, "GENERATE", "V<140,40,-380>/V<0,-90,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 3, "GENERATE", "V<140,40,-360>/V<0,-90,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 4, "GENERATE", "V<140,40,-340>/V<0,-90,0>")
    if be:FLGisOn(119) ~= 1 then
        be:sd("MODELCTRL", "g_dcellwall", 0, "GENERATE", "V<140,40,280>/V<0,0,0>")
    end
    if be:FLGisOn(120) ~= 1 then
        be:sd("MODELCTRL", "g_dcellwall", 1, "GENERATE", "V<140,40,200>/V<0,0,0>")
    end
    if be:FLGisOn(114) == 1 then
        be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_SILENTON")
        be:sd("MODELCTRL", "g_d3door", 2, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    else
        be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
    end
    if be:FLGisOn(115) == 1 then
        be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_SILENTON")
        be:sd("MODELCTRL", "g_d3door", 3, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
    else
        be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_POWERON")
    end
    if be:FLGisOn(116) == 1 then
        be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_SILENTON")
        if be:FLGisOn(141) ~= 1 then
            be:sd("MODELCTRL", "g_d3door", 6, "SQ_SILENTON", 1)
            be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
        end
    else
        be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_POWERON")
    end
    if be:FLGisOn(138) ~= 1 or be:FLGisOn(101) == 1 then
        be:sd("MODELCTRL", "g_d3door", 0, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    end
    if be:FLGisOn(139) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 4, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
    end
    if be:FLGisOn(140) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 5, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
    end
    if be:FLGisOn(100) == 1 then
        be:sd("MODELCTRL", "g_d3door", 1, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    end
    be:sd("MODELCTRL", "g_d3door", 7, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
    be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
    be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT")
    be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT")
-- Very hard: the same again, with doors 8 to 10 and buttons 3 and 4 added.
elseif be:SYSgetDifficulty() == 2 then
    be:sd("MODELCTRL", "g_d3door", 0, "GENERATE", "V<100,40,720>/V<0,0,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 1, "GENERATE", "V<140,40,600>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 2, "GENERATE", "V<140,40,240>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 3, "GENERATE", "V<-20,40,20>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 4, "GENERATE", "V<20,40,-280>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 5, "GENERATE", "V<20,40,-480>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 6, "GENERATE", "V<-60,40,-640>/V<0,0,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d3door", 7, "GENERATE", "V<100,40,-760>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d3door", 8, "GENERATE", "V<140,40,315>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 9, "GENERATE", "V<140,40,365>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d3door", 10, "GENERATE", "V<200,40,-620>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<160,40,40>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 1, "GENERATE", "V<-135,65,-20>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 2, "GENERATE", "V<-100,40,-620>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 3, "GENERATE", "V<180,40,340>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 4, "GENERATE", "V<100,40,-730>/V<0,0,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<140,40,-420>/V<0,-90,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 1, "GENERATE", "V<140,40,-400>/V<0,-90,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 2, "GENERATE", "V<140,40,-380>/V<0,-90,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 3, "GENERATE", "V<140,40,-360>/V<0,-90,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 4, "GENERATE", "V<140,40,-340>/V<0,-90,0>")
    if be:FLGisOn(119) ~= 1 then
        be:sd("MODELCTRL", "g_dcellwall", 0, "GENERATE", "V<140,40,280>/V<0,0,0>")
    end
    if be:FLGisOn(120) ~= 1 then
        be:sd("MODELCTRL", "g_dcellwall", 1, "GENERATE", "V<140,40,200>/V<0,0,0>")
    end
    if be:FLGisOn(114) == 1 then
        be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_SILENTON")
        be:sd("MODELCTRL", "g_d3door", 2, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    else
        be:sd("MODELCTRL", "g_dbutton1", 0, "SQ_POWERON")
    end
    if be:FLGisOn(115) == 1 then
        be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_SILENTON")
        be:sd("MODELCTRL", "g_d3door", 3, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
    else
        be:sd("MODELCTRL", "g_dbutton1", 1, "SQ_POWERON")
    end
    if be:FLGisOn(116) == 1 then
        be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_SILENTON")
        if be:FLGisOn(141) ~= 1 then
            be:sd("MODELCTRL", "g_d3door", 6, "SQ_SILENTON", 1)
            be:sd("HITLANDMODEL", "doorwall07", 0, "OFFHIT")
        end
    else
        be:sd("MODELCTRL", "g_dbutton1", 2, "SQ_POWERON")
    end
    if be:FLGisOn(138) ~= 1 or be:FLGisOn(101) == 1 then
        be:sd("MODELCTRL", "g_d3door", 0, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    end
    if be:FLGisOn(139) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 4, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
    end
    if be:FLGisOn(140) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 5, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall06", 0, "OFFHIT")
    end
    if be:FLGisOn(100) == 1 then
        be:sd("MODELCTRL", "g_d3door", 1, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    end
    be:sd("MODELCTRL", "g_d3door", 7, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall08", 0, "OFFHIT")
    -- Doors 8 and 9 are open on the way in. With flag 121 on (the timed way back) they are shut until button 3 is hit
    -- (flag 117).
    if be:FLGisOn(117) == 1 or be:FLGisOn(121) ~= 1 then
        be:sd("MODELCTRL", "g_dbutton1", 3, "SQ_SILENTON")
        be:sd("MODELCTRL", "g_d3door", 8, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall09", 0, "OFFHIT")
        be:sd("MODELCTRL", "g_d3door", 9, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall10", 0, "OFFHIT")
    else
        be:sd("MODELCTRL", "g_dbutton1", 3, "SQ_POWERON")
    end
    -- Door 10 is the other way round: open at first, and shut once button 4 has been hit (flag 118).
    if be:FLGisOn(118) == 1 then
        be:sd("MODELCTRL", "g_dbutton1", 4, "SQ_SILENTON")
    else
        be:sd("MODELCTRL", "g_dbutton1", 4, "SQ_POWERON")
        be:sd("MODELCTRL", "g_d3door", 10, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall11", 0, "OFFHIT")
    end
else
    -- The developers' warning about an unexpected difficulty; the finished game shows nothing.
    be:MsgBox("エラー：難易度が想定外です。")
end
-- Keeps the picture dark until the stage begins.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
