-- start.lua
-- Sets up the stage before first.lua shows it: places players, damage floors, five doors, three buttons and the boxes
-- for the difficulty, and opens doors already won. When the quest is new it clears flags 100 to 299; with fewer than
-- three players some buttons count as pressed.

-- The two messages of first.lua: place and goal of the quest, the first one also with the announcement that it
-- starts.
mswk61000 = "TALKFONT01/font00/I<10>"
mswk61001 = "TALKFONT01/font00/I<11>"
local local_0
funcStartLayerSet()
-- With the light setting of the options not at 0, two lights of the stage get other colours.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<0.8,0.8,1.0>/V<0.8,0.8,1.0>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.18,0.26,0.08>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
-- 901 is this quest's number in counter 2, which remembers the dungeon that flags 100 to 299 belong to.
local local_1 = 901
-- Another number there means that the quest is new: its flags are cleared.
if be:COUNTERget(2) ~= local_1 then
    be:COUNTERset(2, local_1)
    for flagNo = 100, 299 do
        be:FLGset(flagNo, 0)
    end
    -- Tells first.lua to play the scene of the quest's start and set the time to 0.
    g_intro = 1
end
-- Normal difficulty. The branches for hard and very hard below are the same except for the box groups.
if be:SYSgetDifficulty() == 0 then
    -- Three damage floors; matt01.lua switches them on while a player is in their area.
    be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<260,40,-300>/V<0,-90,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 1, "GENERATE", "V<260,40,-260>/V<0,-90,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 2, "GENERATE", "V<260,40,-220>/V<0,-90,0>")
    -- Doors 0 to 4, all shut at first. The sign SQ_CLEAR means beat the enemies, SQ_BUTTON find the button.
    be:sd("MODELCTRL", "g_d1door", 0, "GENERATE", "V<-200,40,180>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 1, "GENERATE", "V<40,40,180>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 2, "GENERATE", "V<260,40,120>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 3, "GENERATE", "V<260,40,-40>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d1door", 4, "GENERATE", "V<260,40,-200>/V<0,0,0>/SQ_CLEAR")
    -- The three buttons for door 3. Flags 107, 108 and 109 say that button 0, 1 and 2 is on.
    be:sd("MODELCTRL", "g_dbutton2", 0, "GENERATE", "V<220,40,-20>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton2", 1, "GENERATE", "V<260,40,-20>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton2", 2, "GENERATE", "V<300,40,-20>/V<0,0,0>")
    for flagNo = 1, 2 do
        -- Flags 105 and 106: box group 1 and 2 is finished and is not put here again.
        if be:FLGisOn(flagNo + 104) ~= 1 then
            -- E is for normal, H for hard, V for very hard: each difficulty has its own box groups.
            be:sd("GENERATER", nil, -1, "START", format("GBOX-E%02d", flagNo))
        end
    end
    -- With one or two players button 1 counts as pressed, as all three must be on together.
    if be:SYSgetPlayerNinzu() <= 2 then
        be:FLGset(108, 1)
        be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_ONLOOP")
    else
        be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_POWERON")
    end
    -- Somebody playing alone has button 2 counted as pressed too and needs to hit only button 0.
    if be:SYSgetPlayerNinzu() == 1 then
        be:FLGset(109, 1)
        be:sd("MODELCTRL", "g_dbutton2", 2, "SQ_ONLOOP")
    else
        be:sd("MODELCTRL", "g_dbutton2", 2, "SQ_POWERON")
    end
    -- All three buttons are on: they stay on and door 3 is open without its invisible wall.
    if be:FLGisOn(107) + be:FLGisOn(108) + be:FLGisOn(109) == 3 then
        be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_ONLOOP")
        be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_ONLOOP")
        be:sd("MODELCTRL", "g_dbutton2", 2, "SQ_ONLOOP")
        be:sd("MODELCTRL", "g_d1door", 3, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
    else
        be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_POWERON")
    end
    -- Flag 100: enemy group 1 is finished, so door 0 is open.
    if be:FLGisOn(100) == 1 then
        be:sd("MODELCTRL", "g_d1door", 0, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    end
    -- Flag 101: enemy group 2 is finished, so door 1 is open.
    if be:FLGisOn(101) == 1 then
        be:sd("MODELCTRL", "g_d1door", 1, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    end
    -- Flag 103: enemy group 4 is finished. Until then flag 102 (group 3 finished) is cleared, so that group 3 comes
    -- again on each visit.
    if be:FLGisOn(103) ~= 1 then
        be:FLGset(102, 0)
    end
    -- Door 2 always begins open; matg04.lua shuts it when it starts enemy group 4, gene04.lua opens it again.
    be:sd("MODELCTRL", "g_d1door", 2, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    -- Flag 104: enemy group 5 is finished, so door 4 is open.
    if be:FLGisOn(104) == 1 then
        be:sd("MODELCTRL", "g_d1door", 4, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
    end
-- Hard: the same again, with the box groups H.
elseif be:SYSgetDifficulty() == 1 then
    be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<260,40,-300>/V<0,-90,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 1, "GENERATE", "V<260,40,-260>/V<0,-90,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 2, "GENERATE", "V<260,40,-220>/V<0,-90,0>")
    be:sd("MODELCTRL", "g_d1door", 0, "GENERATE", "V<-200,40,180>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 1, "GENERATE", "V<40,40,180>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 2, "GENERATE", "V<260,40,120>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 3, "GENERATE", "V<260,40,-40>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d1door", 4, "GENERATE", "V<260,40,-200>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_dbutton2", 0, "GENERATE", "V<220,40,-20>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton2", 1, "GENERATE", "V<260,40,-20>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton2", 2, "GENERATE", "V<300,40,-20>/V<0,0,0>")
    for flagNo = 1, 2 do
        if be:FLGisOn(flagNo + 104) ~= 1 then
            be:sd("GENERATER", nil, -1, "START", format("GBOX-H%02d", flagNo))
        end
    end
    if be:SYSgetPlayerNinzu() <= 2 then
        be:FLGset(108, 1)
        be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_ONLOOP")
    else
        be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_POWERON")
    end
    if be:SYSgetPlayerNinzu() == 1 then
        be:FLGset(109, 1)
        be:sd("MODELCTRL", "g_dbutton2", 2, "SQ_ONLOOP")
    else
        be:sd("MODELCTRL", "g_dbutton2", 2, "SQ_POWERON")
    end
    if be:FLGisOn(107) + be:FLGisOn(108) + be:FLGisOn(109) == 3 then
        be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_ONLOOP")
        be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_ONLOOP")
        be:sd("MODELCTRL", "g_dbutton2", 2, "SQ_ONLOOP")
        be:sd("MODELCTRL", "g_d1door", 3, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
    else
        be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_POWERON")
    end
    if be:FLGisOn(100) == 1 then
        be:sd("MODELCTRL", "g_d1door", 0, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    end
    if be:FLGisOn(101) == 1 then
        be:sd("MODELCTRL", "g_d1door", 1, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    end
    if be:FLGisOn(103) ~= 1 then
        be:FLGset(102, 0)
    end
    be:sd("MODELCTRL", "g_d1door", 2, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    if be:FLGisOn(104) == 1 then
        be:sd("MODELCTRL", "g_d1door", 4, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
    end
-- Very hard: the same again, with the box groups V.
elseif be:SYSgetDifficulty() == 2 then
    be:sd("MODELCTRL", "g_ddamagefloor", 0, "GENERATE", "V<260,40,-300>/V<0,-90,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 1, "GENERATE", "V<260,40,-260>/V<0,-90,0>")
    be:sd("MODELCTRL", "g_ddamagefloor", 2, "GENERATE", "V<260,40,-220>/V<0,-90,0>")
    be:sd("MODELCTRL", "g_d1door", 0, "GENERATE", "V<-200,40,180>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 1, "GENERATE", "V<40,40,180>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 2, "GENERATE", "V<260,40,120>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d1door", 3, "GENERATE", "V<260,40,-40>/V<0,0,0>/SQ_BUTTON")
    be:sd("MODELCTRL", "g_d1door", 4, "GENERATE", "V<260,40,-200>/V<0,0,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_dbutton2", 0, "GENERATE", "V<220,40,-20>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton2", 1, "GENERATE", "V<260,40,-20>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton2", 2, "GENERATE", "V<300,40,-20>/V<0,0,0>")
    for flagNo = 1, 2 do
        if be:FLGisOn(flagNo + 104) ~= 1 then
            be:sd("GENERATER", nil, -1, "START", format("GBOX-V%02d", flagNo))
        end
    end
    if be:SYSgetPlayerNinzu() <= 2 then
        be:FLGset(108, 1)
        be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_ONLOOP")
    else
        be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_POWERON")
    end
    if be:SYSgetPlayerNinzu() == 1 then
        be:FLGset(109, 1)
        be:sd("MODELCTRL", "g_dbutton2", 2, "SQ_ONLOOP")
    else
        be:sd("MODELCTRL", "g_dbutton2", 2, "SQ_POWERON")
    end
    if be:FLGisOn(107) + be:FLGisOn(108) + be:FLGisOn(109) == 3 then
        be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_ONLOOP")
        be:sd("MODELCTRL", "g_dbutton2", 1, "SQ_ONLOOP")
        be:sd("MODELCTRL", "g_dbutton2", 2, "SQ_ONLOOP")
        be:sd("MODELCTRL", "g_d1door", 3, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
    else
        be:sd("MODELCTRL", "g_dbutton2", 0, "SQ_POWERON")
    end
    if be:FLGisOn(100) == 1 then
        be:sd("MODELCTRL", "g_d1door", 0, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
    end
    if be:FLGisOn(101) == 1 then
        be:sd("MODELCTRL", "g_d1door", 1, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    end
    if be:FLGisOn(103) ~= 1 then
        be:FLGset(102, 0)
    end
    be:sd("MODELCTRL", "g_d1door", 2, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    if be:FLGisOn(104) == 1 then
        be:sd("MODELCTRL", "g_d1door", 4, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
    end
else
    -- The developers' warning about an unexpected difficulty; nothing is shown.
    be:MsgBox("エラー：難易度が想定外です。")
end
-- The screen begins dark; first.lua makes it light.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
