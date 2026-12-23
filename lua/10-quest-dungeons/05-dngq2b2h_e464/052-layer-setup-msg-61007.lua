-- start.lua
-- Sets up the stage once its files are loaded: players, light, doors, coffins, breakable walls, Guilmon and boxes,
-- for difficulty 1 (hard) or 2 (very hard). Flags 120 to 148 tell what is already open, broken or finished, so that
-- it stays so on a return. Very hard adds four buttons, door 4 and a healing place, but has only one return gate.

-- Texts for the end of the quest: all enemies beaten, time up, none beaten yet, quest failed. Not used further down
-- here.
mswk61007 = "TALKFONT01/font00/I<11>"
mswk61008 = "TALKFONT01/font00/I<12>"
mswk61011 = "TALKFONT02/font00/I<13>"
mswk61097 = "TALKFONT01/font00/I<14>"
local local_0
funcStartLayerSet()
-- Other light colours when the light setting in the options is not 0.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.1,1.1,0.9>/V<1.1,1.1,0.9>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.25,0.23,0.2>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
funcPlayerSet()
be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
-- Hard. The very hard part further down repeats most of this.
if be:SYSgetDifficulty() == 1 then
    -- The last word is the sign on the closed door: SQ_BOSS, the boss is behind it; SQ_CLEAR, beat the enemies.
    be:sd("MODELCTRL", "g_d2door", 0, "GENERATE", "V<100,35,-440>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d2door", 1, "GENERATE", "V<-60,35,400>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d2door", 2, "GENERATE", "V<-340,10,280>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d2door", 3, "GENERATE", "V<-220,10,160>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_dcoffin", 0, "GENERATE", "V<-560,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcoffin", 1, "GENERATE", "V<-540,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcoffin", 2, "GENERATE", "V<-520,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcoffin", 3, "GENERATE", "V<-420,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcoffin", 4, "GENERATE", "V<-400,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcoffin", 5, "GENERATE", "V<-320,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcoffin", 6, "GENERATE", "V<-300,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcoffin", 7, "GENERATE", "V<-200,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcoffin", 8, "GENERATE", "V<-160,10,355>/V<0,0,0>")
    -- The three pharaoh coffins belong to enemy groups 8, 7 and 6, in this order.
    be:sd("MODELCTRL", "g_dpharocoffin", 0, "GENERATE", "V<-440,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dpharocoffin", 1, "GENERATE", "V<-280,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dpharocoffin", 2, "GENERATE", "V<-180,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dreturngate", 0, "GENERATE", "V<40,10,120>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dreturngate", 1, "GENERATE", "V<-240,10,480>/V<0,90,0>")
    -- The g_dcap objects are flat lids that hide the rooms behind breakable walls. These three go with wall 0 (flag
    -- 138: broken).
    if be:FLGisOn(138) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 0, "GENERATE", "V<40,0,200>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 1, "GENERATE", "V<40,0,240>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 2, "GENERATE", "V<40,0,280>/V<0,0,0>")
    end
    -- Lids of the room behind wall 1 (flag 139: broken).
    if be:FLGisOn(139) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 3, "GENERATE", "V<-160,0,480>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 4, "GENERATE", "V<-280,0,440>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 5, "GENERATE", "V<-240,0,440>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 6, "GENERATE", "V<-200,0,440>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 7, "GENERATE", "V<-280,0,480>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 8, "GENERATE", "V<-240,0,480>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 9, "GENERATE", "V<-200,0,480>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 10, "GENERATE", "V<-280,0,520>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 11, "GENERATE", "V<-240,0,520>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 12, "GENERATE", "V<-200,0,520>/V<0,0,0>")
    end
    -- This room can be opened from two sides, through wall 2 (flag 140) or wall 5 (flag 143), so either one removes
    -- its lids.
    if be:FLGisOn(140) ~= 1 and be:FLGisOn(143) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 13, "GENERATE", "V<-120,0,360>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 14, "GENERATE", "V<-120,0,320>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 15, "GENERATE", "V<-120,0,280>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 16, "GENERATE", "V<-120,0,240>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 17, "GENERATE", "V<-200,0,200>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 18, "GENERATE", "V<-160,0,200>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 19, "GENERATE", "V<-120,0,200>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 20, "GENERATE", "V<-200,0,160>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 21, "GENERATE", "V<-160,0,160>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 22, "GENERATE", "V<-120,0,160>/V<0,0,0>")
    end
    -- These lids go when wall 3 is broken (flag 141) or when door 3 opens after enemy group 12 (flag 131).
    if be:FLGisOn(141) ~= 1 and be:FLGisOn(131) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 23, "GENERATE", "V<-600,0,360>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 24, "GENERATE", "V<-640,0,320>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 25, "GENERATE", "V<-600,0,320>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 26, "GENERATE", "V<-560,0,320>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 27, "GENERATE", "V<-640,0,280>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 28, "GENERATE", "V<-600,0,280>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 29, "GENERATE", "V<-560,0,280>/V<0,0,0>")
    end
    -- Lids of the room behind wall 4 (flag 142: broken).
    if be:FLGisOn(142) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 30, "GENERATE", "V<-560,0,200>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 31, "GENERATE", "V<-520,0,200>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 32, "GENERATE", "V<-480,0,200>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 33, "GENERATE", "V<-440,0,200>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 34, "GENERATE", "V<-400,0,200>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 35, "GENERATE", "V<-360,0,200>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 36, "GENERATE", "V<-440,0,240>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 37, "GENERATE", "V<-400,0,240>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 38, "GENERATE", "V<-360,0,240>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 39, "GENERATE", "V<-440,0,280>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 40, "GENERATE", "V<-400,0,280>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 41, "GENERATE", "V<-360,0,280>/V<0,0,0>")
    end
    -- These lids go when wall 5 is broken (flag 143) or when door 2 opens after enemy group 10 (flag 129).
    if be:FLGisOn(143) ~= 1 and be:FLGisOn(129) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 42, "GENERATE", "V<-320,0,280>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 43, "GENERATE", "V<-280,0,280>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 44, "GENERATE", "V<-240,0,280>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 45, "GENERATE", "V<-200,0,280>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 46, "GENERATE", "V<-160,0,280>/V<0,0,0>")
    end
    -- The number of enemies to beat: when the players' counters together reach it, the group scripts end the quest.
    g_enemyAmount = 302
    -- Stock of mummies: groups 4, 13 and 14 are started again only while it lasts and the tower stands.
    g_mummyStock = 30
    be:sd("MODELCTRL", "n_girumon", 0, "GENERATE", "V<85,10,-260>/V<0,-90,0>")
    -- Box group 1 of the hard level, unless it is already finished (flag 134).
    if be:FLGisOn(134) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GBOX-H01")
    end
    -- A stone the players can break (flag 136: broken).
    if be:FLGisOn(136) ~= 1 then
        be:sd("MODELCTRL", "g_d2bkstone", 0, "GENERATE", "V<430,10,-440>/V<0,0,0>")
    end
    -- The tower: while it stands, enemy groups 4, 13 and 14 keep coming back. Flag 137: destroyed.
    if be:FLGisOn(137) ~= 1 then
        be:sd("MODELCTRL", "g_d2dktower", 0, "GENERATE", "V<40,10,-260>/V<0,0,0>")
    end
    -- The six breakable walls, each with its own flag, 138 to 143, set when it is broken.
    if be:FLGisOn(138) ~= 1 then
        be:sd("MODELCTRL", "g_d2bkwall", 0, "GENERATE", "V<40,10,175>/V<0,180,0>")
    end
    if be:FLGisOn(139) ~= 1 then
        be:sd("MODELCTRL", "g_d2bkwall", 1, "GENERATE", "V<-135,10,480>/V<0,90,0>")
    end
    if be:FLGisOn(140) ~= 1 then
        be:sd("MODELCTRL", "g_d2bkwall", 2, "GENERATE", "V<-120,10,385>/V<0,0,0>")
    end
    if be:FLGisOn(141) ~= 1 then
        be:sd("MODELCTRL", "g_d2bkwall", 3, "GENERATE", "V<-600,10,385>/V<0,0,0>/SQ_CUTLEFT")
    end
    if be:FLGisOn(142) ~= 1 then
        be:sd("MODELCTRL", "g_d2bkwall", 4, "GENERATE", "V<-585,10,200>/V<0,-90,0>")
    end
    if be:FLGisOn(143) ~= 1 then
        be:sd("MODELCTRL", "g_d2bkwall", 5, "GENERATE", "V<-135,10,280>/V<0,90,0>")
    end
    -- Door 0 is open already if enemy group 1 is finished (flag 120).
    if be:FLGisOn(120) == 1 then
        be:sd("MODELCTRL", "g_d2door", 0, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
        -- Notes that door 0 is open; matg01.lua otherwise opens it after 30 seconds.
        g_door01 = 1
    end
    -- Door 1 is open if enemy group 5 is finished (flag 124).
    if be:FLGisOn(124) == 1 then
        be:sd("MODELCTRL", "g_d2door", 1, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    end
    -- Pharaoh coffins stand open if their enemy groups 6, 7 and 8 are finished (flags 125 to 127).
    if be:FLGisOn(125) == 1 then
        be:sd("MODELCTRL", "g_dpharocoffin", 2, "SQ_OPEN")
    end
    if be:FLGisOn(126) == 1 then
        be:sd("MODELCTRL", "g_dpharocoffin", 1, "SQ_OPEN")
    end
    if be:FLGisOn(127) == 1 then
        be:sd("MODELCTRL", "g_dpharocoffin", 0, "SQ_OPEN")
    end
    -- Doors 2 and 3 are open if enemy groups 10 and 12 are finished (flags 129 and 131).
    if be:FLGisOn(129) == 1 then
        be:sd("MODELCTRL", "g_d2door", 2, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    end
    if be:FLGisOn(131) == 1 then
        be:sd("MODELCTRL", "g_d2door", 3, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
    end
    -- There is no door 4 on hard, so its invisible wall is made passable.
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_dreturngate", 0, "SQ_POWERON")
    be:sd("MODELCTRL", "g_dreturngate", 1, "SQ_POWERON")
-- Very hard. Only what differs from hard is explained below.
elseif be:SYSgetDifficulty() == 2 then
    be:sd("MODELCTRL", "g_d2door", 0, "GENERATE", "V<100,35,-440>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_d2door", 1, "GENERATE", "V<-60,35,400>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d2door", 2, "GENERATE", "V<-340,10,280>/V<0,90,0>/SQ_CLEAR")
    be:sd("MODELCTRL", "g_d2door", 3, "GENERATE", "V<-220,10,160>/V<0,90,0>/SQ_CLEAR")
    -- Door 4, only here: closes off the room with the buttons and the healing place.
    be:sd("MODELCTRL", "g_d2door", 4, "GENERATE", "V<-180,10,480>/V<0,90,0>/SQ_BOSS")
    be:sd("MODELCTRL", "g_dcoffin", 0, "GENERATE", "V<-560,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcoffin", 1, "GENERATE", "V<-540,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcoffin", 2, "GENERATE", "V<-520,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcoffin", 3, "GENERATE", "V<-420,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcoffin", 4, "GENERATE", "V<-400,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcoffin", 5, "GENERATE", "V<-320,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcoffin", 6, "GENERATE", "V<-300,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcoffin", 7, "GENERATE", "V<-200,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dcoffin", 8, "GENERATE", "V<-160,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dpharocoffin", 0, "GENERATE", "V<-440,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dpharocoffin", 1, "GENERATE", "V<-280,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dpharocoffin", 2, "GENERATE", "V<-180,10,355>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dreturngate", 0, "GENERATE", "V<40,10,120>/V<0,0,0>")
    -- Four buttons to hit around the healing place, which stands where hard has its second return gate.
    be:sd("MODELCTRL", "g_dbutton1", 0, "GENERATE", "V<-280,10,440>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 1, "GENERATE", "V<-200,10,440>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 2, "GENERATE", "V<-280,10,520>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dbutton1", 3, "GENERATE", "V<-200,10,520>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dhpheal", 0, "GENERATE", "V<-240,10,480>/V<0,0,0>")
    be:sd("MODELCTRL", "g_dhphealeffect", 0, "GENERATE", "V<-240,10,480>/V<0,0,0>")
    if be:FLGisOn(138) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 0, "GENERATE", "V<40,0,200>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 1, "GENERATE", "V<40,0,240>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 2, "GENERATE", "V<40,0,280>/V<0,0,0>")
    end
    if be:FLGisOn(139) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 3, "GENERATE", "V<-160,0,480>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 4, "GENERATE", "V<-280,0,440>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 5, "GENERATE", "V<-240,0,440>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 6, "GENERATE", "V<-200,0,440>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 7, "GENERATE", "V<-280,0,480>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 8, "GENERATE", "V<-240,0,480>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 9, "GENERATE", "V<-200,0,480>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 10, "GENERATE", "V<-280,0,520>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 11, "GENERATE", "V<-240,0,520>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 12, "GENERATE", "V<-200,0,520>/V<0,0,0>")
    end
    if be:FLGisOn(140) ~= 1 and be:FLGisOn(143) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 13, "GENERATE", "V<-120,0,360>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 14, "GENERATE", "V<-120,0,320>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 15, "GENERATE", "V<-120,0,280>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 16, "GENERATE", "V<-120,0,240>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 17, "GENERATE", "V<-200,0,200>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 18, "GENERATE", "V<-160,0,200>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 19, "GENERATE", "V<-120,0,200>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 20, "GENERATE", "V<-200,0,160>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 21, "GENERATE", "V<-160,0,160>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 22, "GENERATE", "V<-120,0,160>/V<0,0,0>")
    end
    if be:FLGisOn(141) ~= 1 and be:FLGisOn(131) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 23, "GENERATE", "V<-600,0,360>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 24, "GENERATE", "V<-640,0,320>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 25, "GENERATE", "V<-600,0,320>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 26, "GENERATE", "V<-560,0,320>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 27, "GENERATE", "V<-640,0,280>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 28, "GENERATE", "V<-600,0,280>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 29, "GENERATE", "V<-560,0,280>/V<0,0,0>")
    end
    if be:FLGisOn(142) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 30, "GENERATE", "V<-560,0,200>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 31, "GENERATE", "V<-520,0,200>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 32, "GENERATE", "V<-480,0,200>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 33, "GENERATE", "V<-440,0,200>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 34, "GENERATE", "V<-400,0,200>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 35, "GENERATE", "V<-360,0,200>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 36, "GENERATE", "V<-440,0,240>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 37, "GENERATE", "V<-400,0,240>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 38, "GENERATE", "V<-360,0,240>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 39, "GENERATE", "V<-440,0,280>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 40, "GENERATE", "V<-400,0,280>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 41, "GENERATE", "V<-360,0,280>/V<0,0,0>")
    end
    if be:FLGisOn(143) ~= 1 and be:FLGisOn(129) ~= 1 then
        be:sd("MODELCTRL", "g_dcap", 42, "GENERATE", "V<-320,0,280>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 43, "GENERATE", "V<-280,0,280>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 44, "GENERATE", "V<-240,0,280>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 45, "GENERATE", "V<-200,0,280>/V<0,0,0>")
        be:sd("MODELCTRL", "g_dcap", 46, "GENERATE", "V<-160,0,280>/V<0,0,0>")
    end
    g_enemyAmount = 302
    g_mummyStock = 30
    be:sd("MODELCTRL", "n_girumon", 0, "GENERATE", "V<85,10,-260>/V<0,-90,0>")
    -- Very hard has its own boxes: group V01 (flag 134: finished) and group V02 (flag 135).
    if be:FLGisOn(134) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GBOX-V01")
    end
    -- Flag 135 is set when group V02 is finished, but also when all four buttons have been hit.
    if be:FLGisOn(135) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GBOX-V02")
    end
    if be:FLGisOn(136) ~= 1 then
        be:sd("MODELCTRL", "g_d2bkstone", 0, "GENERATE", "V<430,10,-440>/V<0,0,0>")
    end
    if be:FLGisOn(137) ~= 1 then
        be:sd("MODELCTRL", "g_d2dktower", 0, "GENERATE", "V<40,10,-260>/V<0,0,0>")
    end
    if be:FLGisOn(138) ~= 1 then
        be:sd("MODELCTRL", "g_d2bkwall", 0, "GENERATE", "V<40,10,175>/V<0,180,0>")
    end
    if be:FLGisOn(139) ~= 1 then
        be:sd("MODELCTRL", "g_d2bkwall", 1, "GENERATE", "V<-135,10,480>/V<0,90,0>")
    end
    if be:FLGisOn(140) ~= 1 then
        be:sd("MODELCTRL", "g_d2bkwall", 2, "GENERATE", "V<-120,10,385>/V<0,0,0>")
    end
    if be:FLGisOn(141) ~= 1 then
        be:sd("MODELCTRL", "g_d2bkwall", 3, "GENERATE", "V<-600,10,385>/V<0,0,0>/SQ_CUTLEFT")
    end
    if be:FLGisOn(142) ~= 1 then
        be:sd("MODELCTRL", "g_d2bkwall", 4, "GENERATE", "V<-585,10,200>/V<0,-90,0>")
    end
    if be:FLGisOn(143) ~= 1 then
        be:sd("MODELCTRL", "g_d2bkwall", 5, "GENERATE", "V<-135,10,280>/V<0,90,0>")
    end
    if be:FLGisOn(120) == 1 then
        be:sd("MODELCTRL", "g_d2door", 0, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall01", 0, "OFFHIT")
        g_door01 = 1
    end
    if be:FLGisOn(124) == 1 then
        be:sd("MODELCTRL", "g_d2door", 1, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall02", 0, "OFFHIT")
    end
    if be:FLGisOn(125) == 1 then
        be:sd("MODELCTRL", "g_dpharocoffin", 2, "SQ_OPEN")
    end
    if be:FLGisOn(126) == 1 then
        be:sd("MODELCTRL", "g_dpharocoffin", 1, "SQ_OPEN")
    end
    if be:FLGisOn(127) == 1 then
        be:sd("MODELCTRL", "g_dpharocoffin", 0, "SQ_OPEN")
    end
    if be:FLGisOn(129) == 1 then
        be:sd("MODELCTRL", "g_d2door", 2, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall03", 0, "OFFHIT")
    end
    if be:FLGisOn(131) == 1 then
        be:sd("MODELCTRL", "g_d2door", 3, "SQ_SILENTON", 1)
        be:sd("HITLANDMODEL", "doorwall04", 0, "OFFHIT")
    end
    -- Buttons already hit (flags 145 to 148) are on; the others are ready to be hit.
    for ramNo = 0, 3 do
        if be:FLGisOn(145 + ramNo) == 1 then
            be:sd("MODELCTRL", "g_dbutton1", ramNo, "SQ_SILENTON")
        else
            be:sd("MODELCTRL", "g_dbutton1", ramNo, "SQ_POWERON")
        end
    end
    -- Door 4 is open at first. matt01.lua shuts it when all players stand inside; hitting all four buttons opens it
    -- again.
    be:sd("MODELCTRL", "g_d2door", 4, "SQ_SILENTON", 1)
    be:sd("HITLANDMODEL", "doorwall05", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_dreturngate", 0, "SQ_POWERON")
-- Normal difficulty is not provided for: only a developers' warning, which shows nothing in the finished game.
else
    be:MsgBox("エラー：難易度が想定外です。")
end
-- The screen starts dark; first.lua fades the picture in.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
