-- start.lua
-- Sets up the stage once its files are loaded: places players, cannons, levers, gates and blocks, and starts the
-- music. Gates already opened by levers (flags 71 and 72, city gate/lever states) or needed for the quest under way
-- (flags 376 to 381) stand open.
funcStartLayerSet()
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.0,1.1,0.85>/V<1.0,1.1,0.85>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.2,0.15,0.3>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
be:sd("MATCTRL", nil, -1, "PAUSE")
funcPlayerSet()
if be:PLAYERgetPos() == 0 then
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
elseif be:PLAYERgetPos() == 3 then
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
else
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT", 1)
end
mswk61097 = "TALKFONT01/font00/I<42>"
mswk61090 = "TALKFONT01/font00/I<43>"
be:sd("MODELCTRL", "g_bossymbolz04", 0, "GENERATE", "V<105,20,25>/V<0,-45,0>")
be:sd("MODELCTRL", "g_bossymbolz04", 1, "GENERATE", "V<-215,20,25>/V<0,45,0>")
be:sd("MODELCTRL", "g_bossymbolz04", 2, "GENERATE", "V<105,20,175>/V<0,-135,0>")
be:sd("MODELCTRL", "g_bossymbolz04", 3, "GENERATE", "V<-216.25,20,175>/V<0,135,0>")
be:sd("MODELCTRL", "g_cannon01", 0, "GENERATE", "V<335,50,-45>/V<0,0,0>")
be:sd("MODELCTRL", "g_cannon01", 1, "GENERATE", "V<285,50,-45>/V<0,0,0>")
be:sd("MODELCTRL", "g_cannon01", 2, "GENERATE", "V<335,50,245>/V<0,180,0>")
be:sd("MODELCTRL", "g_cannon01", 3, "GENERATE", "V<285,50,245>/V<0,180,0>")
be:sd("MODELCTRL", "g_cannon01", 4, "GENERATE", "V<-395,50,-65>/V<0,0,0>")
be:sd("MODELCTRL", "g_cannon01", 5, "GENERATE", "V<-445,50,-65>/V<0,0,0>")
be:sd("MODELCTRL", "g_cannon01", 6, "GENERATE", "V<-395,50,-45>/V<0,0,0>")
be:sd("MODELCTRL", "g_cannon01", 7, "GENERATE", "V<-445,50,-45>/V<0,0,0>")
be:sd("MODELCTRL", "g_cannon01", 8, "GENERATE", "V<-395,50,245>/V<0,180,0>")
be:sd("MODELCTRL", "g_cannon01", 9, "GENERATE", "V<-445,50,245>/V<0,180,0>")
be:sd("MODELCTRL", "g_cannon01", 10, "GENERATE", "V<-395,50,265>/V<0,180,0>")
be:sd("MODELCTRL", "g_cannon01", 11, "GENERATE", "V<-445,50,265>/V<0,180,0>")
be:sd("MODELCTRL", "g_cannon02", 0, "GENERATE", "V<310,50,20>/V<0,180,0>")
be:sd("MODELCTRL", "g_cannon02", 1, "GENERATE", "V<310,50,180>/V<0,0,0>")
be:sd("MODELCTRL", "g_cannon02", 2, "GENERATE", "V<-420,50,20>/V<0,180,0>")
be:sd("MODELCTRL", "g_cannon02", 3, "GENERATE", "V<-420,50,180>/V<0,0,0>")
be:sd("MODELCTRL", "g_dgate01z04", 0, "GENERATE", "V<-75,90,-125>/V<0,0,0>")
be:sd("MODELCTRL", "g_dgate01z04", 1, "GENERATE", "V<35,70,-125>/V<0,0,0>")
be:sd("MODELCTRL", "g_dgate01z04", 2, "GENERATE", "V<-145,70,325>/V<0,180,0>")
be:sd("MODELCTRL", "g_dgate01z04", 3, "GENERATE", "V<-35,90,325>/V<0,180,0>")
be:sd("MODELCTRL", "g_dgate02z04", 0, "GENERATE", "V<165,60,185>/V<0,-90,0>")
be:sd("MODELCTRL", "g_dgate02z04", 1, "GENERATE", "V<-275,60,15>/V<0,90,0>")
be:sd("MODELCTRL", "g_dgate02z04", 2, "GENERATE", "V<-175,60,-95>/V<0,90,0>")
be:sd("MODELCTRL", "g_dgate02z04", 3, "GENERATE", "V<-35,60,-125>/V<0,0,0>")
be:sd("MODELCTRL", "g_dgate02z04", 4, "GENERATE", "V<-75,60,325>/V<0,180,0>")
be:sd("MODELCTRL", "g_dgate02z04", 5, "GENERATE", "V<65,60,295>/V<0,-90,0>")
be:sd("MODELCTRL", "g_lever01z04", 0, "GENERATE", "V<335,50,-85>/V<0,0,0>")
be:sd("MODELCTRL", "g_lever01z04", 1, "GENERATE", "V<285,50,-85>/V<0,0,0>")
be:sd("MODELCTRL", "g_lever01z04", 2, "GENERATE", "V<335,50,285>/V<0,180,0>")
be:sd("MODELCTRL", "g_lever01z04", 3, "GENERATE", "V<285,50,285>/V<0,180,0>")
be:sd("MODELCTRL", "g_popblockz04", 0, "GENERATE", "V<60,-30,100>/V<0,0,0>")
be:sd("MODELCTRL", "g_popblockz04", 1, "GENERATE", "V<-170,-30,100>/V<0,0,0>")
be:sd("MODELCTRL", "g_upblockz04", 0, "GENERATE", "V<80,00,-40>/V<0,0,0>")
be:sd("HITLANDMODEL", "hitupblockz040", 0, "OFFHIT")
be:sd("MODELCTRL", "g_upblockz04", 1, "GENERATE", "V<-190,00,240>/V<0,0,0>")
be:sd("HITLANDMODEL", "hitupblockz041", 0, "OFFHIT")
be:sd("MODELCTRL", "g_upblockz04", 2, "GENERATE", "V<80,00,240>/V<0,0,0>")
be:sd("HITLANDMODEL", "hitupblockz042", 0, "OFFHIT")
be:sd("MODELCTRL", "g_upblockz04", 3, "GENERATE", "V<-190,00,-40>/V<0,0,0>")
be:sd("HITLANDMODEL", "hitupblockz043", 0, "OFFHIT")
be:sd("MODELCTRL", "g_upblockz04", 4, "GENERATE", "V<0,00,-80>/V<0,0,0>")
be:sd("HITLANDMODEL", "hitupblockz044", 0, "OFFHIT")
be:sd("MODELCTRL", "g_upblockz04", 5, "GENERATE", "V<-140,00,-80>/V<0,0,0>")
be:sd("HITLANDMODEL", "hitupblockz045", 0, "OFFHIT")
be:sd("MODELCTRL", "g_upblockz04", 6, "GENERATE", "V<30,00,280>/V<0,0,0>")
be:sd("HITLANDMODEL", "hitupblockz046", 0, "OFFHIT")
be:sd("MODELCTRL", "g_upblockz04", 7, "GENERATE", "V<-110,00,280>/V<0,0,0>")
be:sd("HITLANDMODEL", "hitupblockz047", 0, "OFFHIT")
be:sd("MODELCTRL", "g_entrywayz04", 0, "GENERATE", "V<-650,39.989,-329.899>/V<0,0,0>")
be:sd("MODELCTRL", "r_starshipz041", 0, "GENERATE", "V<0,0,0>/V<0,0,0>")
be:sd("MODELCTRL", "g_starshipz04", 0, "GENERATE", "V<0,0,0>/V<0,0,0>")
be:sd("MODELCTRL", "g_ringz04", 0, "GENERATE", "V<-650,0,-370>/V<0,45,0>")
be:sd("MODELCTRL", "g_ringz04", 1, "GENERATE", "V<-650,0,-370>/V<0,135,0>")
be:sd("MODELCTRL", "g_ringz04", 2, "GENERATE", "V<-650,0,-370>/V<0,225,0>")
be:sd("MODELCTRL", "g_ringz04", 3, "GENERATE", "V<-650,0,-370>/V<0,315,0>")
be:sd("MODELCTRL", "g_searcheyez04", 0, "GENERATE", "V<-10.071,49.815,0.218>/V<0,135,0>")
be:sd("MODELCTRL", "g_searcheyez04", 1, "GENERATE", "V<-100.071,49.815,0.218>/V<0,-135,0>")
be:sd("MODELCTRL", "g_searcheyez04", 2, "GENERATE", "V<-10.071,49.815,200.218>/V<0,45,0>")
be:sd("MODELCTRL", "g_searcheyez04", 3, "GENERATE", "V<-100.071,49.815,200.218>/V<0,-45,0>")
be:sd("MODELCTRL", "g_searcheyez04", 4, "GENERATE", "V<89.928,49.815,70.218>/V<0,90,0>")
be:sd("MODELCTRL", "g_searcheyez04", 5, "GENERATE", "V<89.928,49.815,130.218>/V<0,90,0>")
be:sd("MODELCTRL", "g_searcheyez04", 6, "GENERATE", "V<-200.071,49.815,70.218>/V<0,-90,0>")
be:sd("MODELCTRL", "g_searcheyez04", 7, "GENERATE", "V<-200.071,49.815,130.218>/V<0,-90,0>")
be:FLGset(0, 1)
be:DMsetLua("startnpc.lua")
be:DMrun()
be:sd("MODELCTRL", "g_upblockz04", 0, "MOVETRANS", "V<80,20,-40>/V<0,0,0>")
be:sd("HITLANDMODEL", "hitupblockz040", 0, "ONHIT")
be:sd("MODELCTRL", "g_upblockz04", 1, "MOVETRANS", "V<-190,20,240>/V<0,0,0>")
be:sd("HITLANDMODEL", "hitupblockz041", 0, "ONHIT")
be:sd("HITLANDMODEL", "hitdgate01z040", 0, "ONHIT")
be:sd("HITLANDMODEL", "hitdgate01z041", 0, "ONHIT")
be:sd("HITLANDMODEL", "hitdgate01z042", 0, "ONHIT")
be:sd("HITLANDMODEL", "hitdgate01z043", 0, "ONHIT")
be:sd("HITLANDMODEL", "hitdgate02z040", 0, "ONHIT")
be:sd("HITLANDMODEL", "hitdgate02z041", 0, "ONHIT")
be:sd("HITLANDMODEL", "hitdgate02z042", 0, "ONHIT")
be:sd("HITLANDMODEL", "hitdgate02z043", 0, "ONHIT")
be:sd("HITLANDMODEL", "hitdgate02z044", 0, "ONHIT")
be:sd("HITLANDMODEL", "hitdgate02z045", 0, "ONHIT")
if be:SYSctlFlagFolder("IS", 9) == 1 and be:SYSctlFlagFolder("IS", 10) == 1 then
    be:FLGset(905, 1)
    be:sd("MODELCTRL", "g_entrywayz04", 0, "SQ_SILENTON")
end
if be:FLGisOn(71) == 1 then
    be:sd("MODELCTRL", "g_lever01z04", 0, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_lever01z04", 3, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_dgate02z04", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "hitdgate02z040", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_upblockz04", 2, "MOVETRANS", "V<80,20,240>/V<0,0,0>")
    be:sd("HITLANDMODEL", "hitupblockz042", 0, "ONHIT")
end
if be:FLGisOn(72) == 1 then
    be:sd("MODELCTRL", "g_lever01z04", 1, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_lever01z04", 2, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_dgate02z04", 1, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "hitdgate02z041", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_upblockz04", 3, "MOVETRANS", "V<-190,20,-40>/V<0,0,0>")
    be:sd("HITLANDMODEL", "hitupblockz043", 0, "ONHIT")
end
if be:FLGisOn(376) == 1 or be:FLGisOn(377) == 1 or be:FLGisOn(378) == 1 or be:FLGisOn(379) == 1 or be:FLGisOn(380) == 1 or be:FLGisOn(381) == 1 then
    be:sd("MODELCTRL", "g_cytelep1", 0, "GENERATE", "V<0,27,100>/V<0,0,0>")
    be:sd("MODELCTRL", "g_cytelep1", 0, "SQ_POWERON")
    be:sd("MODELCTRL", "g_popblockz04", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "hitpopblockz040", 0, "OFFHIT")
    be:sd("HITLANDMODEL", "hitpopblockz041", 0, "ONHIT")
else
    be:sd("HITLANDMODEL", "hitpopblockz040", 0, "ONHIT")
    be:sd("HITLANDMODEL", "hitpopblockz041", 0, "ONHIT")
end
if be:FLGisOn(376) == 1 then
    be:sd("MODELCTRL", "g_dgate01z04", 1, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "hitdgate01z041", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_upblockz04", 4, "MOVETRANS", "V<0,20,-80>/V<0,0,0>")
    be:sd("HITLANDMODEL", "hitupblockz044", 0, "ONHIT")
    be:sd("MODELCTRL", "g_upblockz04", 0, "MOVETRANS", "V<80,0,-40>/V<0,0,0>")
    be:sd("HITLANDMODEL", "hitupblockz040", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_upblockz04", 1, "MOVETRANS", "V<-190,0,240>/V<0,0,0>")
    be:sd("HITLANDMODEL", "hitupblockz041", 0, "OFFHIT")
end
if be:FLGisOn(377) == 1 then
    be:sd("MODELCTRL", "g_upblockz04", 0, "MOVETRANS", "V<80,0,-40>/V<0,0,0>")
    be:sd("HITLANDMODEL", "hitupblockz040", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_upblockz04", 1, "MOVETRANS", "V<-190,0,240>/V<0,0,0>")
    be:sd("HITLANDMODEL", "hitupblockz041", 0, "OFFHIT")
    if be:FLGisOn(385) == 0 then
        be:sd("MODELCTRL", "g_dgate02z04", 3, "SQ_SILENTON")
        be:sd("HITLANDMODEL", "hitdgate02z043", 0, "OFFHIT")
        be:sd("MODELCTRL", "g_upblockz04", 4, "MOVETRANS", "V<0,20,-80>/V<0,0,0>")
        be:sd("HITLANDMODEL", "hitupblockz044", 0, "ONHIT")
    end
else
end
if be:FLGisOn(378) == 1 then
    be:sd("MODELCTRL", "g_upblockz04", 0, "MOVETRANS", "V<80,0,-40>/V<0,0,0>")
    be:sd("HITLANDMODEL", "hitupblockz040", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_upblockz04", 1, "MOVETRANS", "V<-190,0,240>/V<0,0,0>")
    be:sd("HITLANDMODEL", "hitupblockz041", 0, "OFFHIT")
    if be:FLGisOn(386) == 0 then
        be:sd("MODELCTRL", "g_dgate01z04", 0, "SQ_SILENTON")
        be:sd("HITLANDMODEL", "hitdgate01z040", 0, "OFFHIT")
        be:sd("MODELCTRL", "g_upblockz04", 5, "MOVETRANS", "V<-140,20,-80>/V<0,0,0>")
        be:sd("HITLANDMODEL", "hitupblockz045", 0, "ONHIT")
    end
else
end
if be:FLGisOn(379) == 1 then
    be:sd("MODELCTRL", "g_upblockz04", 0, "MOVETRANS", "V<80,0,-40>/V<0,0,0>")
    be:sd("HITLANDMODEL", "hitupblockz040", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_upblockz04", 1, "MOVETRANS", "V<-190,0,240>/V<0,0,0>")
    be:sd("HITLANDMODEL", "hitupblockz041", 0, "OFFHIT")
    if be:FLGisOn(387) == 0 then
        be:sd("MODELCTRL", "g_dgate02z04", 2, "SQ_SILENTON")
        be:sd("HITLANDMODEL", "hitdgate02z042", 0, "OFFHIT")
        be:sd("MODELCTRL", "g_upblockz04", 5, "MOVETRANS", "V<-140,20,-80>/V<0,0,0>")
        be:sd("HITLANDMODEL", "hitupblockz045", 0, "ONHIT")
    end
else
end
if be:FLGisOn(380) == 1 then
    be:sd("MODELCTRL", "g_dgate02z04", 5, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "hitdgate02z045", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_upblockz04", 6, "MOVETRANS", "V<30,20,280>/V<0,0,0>")
    be:sd("HITLANDMODEL", "hitupblockz046", 0, "ONHIT")
    be:sd("MODELCTRL", "g_upblockz04", 0, "MOVETRANS", "V<80,0,-40>/V<0,0,0>")
    be:sd("HITLANDMODEL", "hitupblockz040", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_upblockz04", 1, "MOVETRANS", "V<-190,0,240>/V<0,0,0>")
    be:sd("HITLANDMODEL", "hitupblockz041", 0, "OFFHIT")
end
if be:FLGisOn(381) == 1 then
    be:sd("MODELCTRL", "g_upblockz04", 0, "MOVETRANS", "V<80,0,-40>/V<0,0,0>")
    be:sd("HITLANDMODEL", "hitupblockz040", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_upblockz04", 1, "MOVETRANS", "V<-190,0,240>/V<0,0,0>")
    be:sd("HITLANDMODEL", "hitupblockz041", 0, "OFFHIT")
    if be:FLGisOn(389) == 0 then
        be:sd("MODELCTRL", "g_dgate01z04", 3, "SQ_SILENTON")
        be:sd("HITLANDMODEL", "hitdgate01z043", 0, "OFFHIT")
        be:sd("MODELCTRL", "g_upblockz04", 6, "MOVETRANS", "V<30,20,280>/V<0,0,0>")
        be:sd("HITLANDMODEL", "hitupblockz046", 0, "ONHIT")
    end
else
end
if be:SYSgetDifficulty() == 0 then
    if be:FLGisOn(469) == 1 and be:FLGisOn(376) == 0 and be:FLGisOn(377) == 0 and be:FLGisOn(378) == 0 and be:FLGisOn(379) == 0 and be:FLGisOn(380) == 0 and be:FLGisOn(381) == 0 then
        be:sd("MODELCTRL", "g_dgate02z04", 4, "SQ_SILENTON")
        be:sd("HITLANDMODEL", "hitdgate02z044", 0, "OFFHIT")
        be:sd("MODELCTRL", "g_upblockz04", 7, "MOVETRANS", "V<-110,20,280>/V<0,0,0>")
        be:sd("HITLANDMODEL", "hitupblockz047", 0, "ONHIT")
    else
    end
elseif be:SYSgetDifficulty() == 1 then
    if be:FLGisOn(471) == 1 and be:FLGisOn(376) == 0 and be:FLGisOn(377) == 0 and be:FLGisOn(378) == 0 and be:FLGisOn(379) == 0 and be:FLGisOn(380) == 0 and be:FLGisOn(381) == 0 then
        be:sd("MODELCTRL", "g_dgate02z04", 4, "SQ_SILENTON")
        be:sd("HITLANDMODEL", "hitdgate02z044", 0, "OFFHIT")
        be:sd("MODELCTRL", "g_upblockz04", 7, "MOVETRANS", "V<-110,20,280>/V<0,0,0>")
        be:sd("HITLANDMODEL", "hitupblockz047", 0, "ONHIT")
    else
    end
elseif be:SYSgetDifficulty() == 2 and be:FLGisOn(473) == 1 and be:FLGisOn(376) == 0 and be:FLGisOn(377) == 0 and be:FLGisOn(378) == 0 and be:FLGisOn(379) == 0 and be:FLGisOn(380) == 0 and be:FLGisOn(381) == 0 then
    be:sd("MODELCTRL", "g_dgate02z04", 4, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "hitdgate02z044", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_upblockz04", 7, "MOVETRANS", "V<-110,20,280>/V<0,0,0>")
    be:sd("HITLANDMODEL", "hitupblockz047", 0, "ONHIT")
else
end
if be:SYSgetDifficulty() == 0 then
    if be:FLGisOn(470) == 1 and be:FLGisOn(376) == 0 and be:FLGisOn(377) == 0 and be:FLGisOn(378) == 0 and be:FLGisOn(379) == 0 and be:FLGisOn(380) == 0 and be:FLGisOn(381) == 0 then
        be:sd("MODELCTRL", "g_dgate01z04", 2, "SQ_SILENTON")
        be:sd("HITLANDMODEL", "hitdgate01z042", 0, "OFFHIT")
        be:sd("MODELCTRL", "g_upblockz04", 7, "MOVETRANS", "V<-110,20,280>/V<0,0,0>")
        be:sd("HITLANDMODEL", "hitupblockz047", 0, "ONHIT")
    else
    end
elseif be:SYSgetDifficulty() == 1 then
    if be:FLGisOn(472) == 1 and be:FLGisOn(376) == 0 and be:FLGisOn(377) == 0 and be:FLGisOn(378) == 0 and be:FLGisOn(379) == 0 and be:FLGisOn(380) == 0 and be:FLGisOn(381) == 0 then
        be:sd("MODELCTRL", "g_dgate01z04", 2, "SQ_SILENTON")
        be:sd("HITLANDMODEL", "hitdgate01z042", 0, "OFFHIT")
        be:sd("MODELCTRL", "g_upblockz04", 7, "MOVETRANS", "V<-110,20,280>/V<0,0,0>")
        be:sd("HITLANDMODEL", "hitupblockz047", 0, "ONHIT")
    else
    end
elseif be:SYSgetDifficulty() == 2 and be:FLGisOn(474) == 1 and be:FLGisOn(376) == 0 and be:FLGisOn(377) == 0 and be:FLGisOn(378) == 0 and be:FLGisOn(379) == 0 and be:FLGisOn(380) == 0 and be:FLGisOn(381) == 0 then
    be:sd("MODELCTRL", "g_dgate01z04", 2, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "hitdgate01z042", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_upblockz04", 7, "MOVETRANS", "V<-110,20,280>/V<0,0,0>")
    be:sd("HITLANDMODEL", "hitupblockz047", 0, "ONHIT")
else
end
be:sd("MODELCTRL", "g_cannon01", 0, "SQ_POWERON")
be:sd("MODELCTRL", "g_cannon01", 1, "SQ_POWERON")
be:sd("MODELCTRL", "g_cannon01", 2, "SQ_POWERON")
be:sd("MODELCTRL", "g_cannon01", 3, "SQ_POWERON")
be:sd("MODELCTRL", "g_cannon01", 4, "SQ_POWERON")
be:sd("MODELCTRL", "g_cannon01", 5, "SQ_POWERON")
be:sd("MODELCTRL", "g_cannon01", 6, "SQ_POWERON")
be:sd("MODELCTRL", "g_cannon01", 7, "SQ_POWERON")
be:sd("MODELCTRL", "g_cannon01", 8, "SQ_POWERON")
be:sd("MODELCTRL", "g_cannon01", 9, "SQ_POWERON")
be:sd("MODELCTRL", "g_cannon01", 10, "SQ_POWERON")
be:sd("MODELCTRL", "g_cannon01", 11, "SQ_POWERON")
be:sd("MODELCTRL", "g_cannon02", 0, "SQ_POWERON")
be:sd("MODELCTRL", "g_cannon02", 1, "SQ_POWERON")
be:sd("MODELCTRL", "g_cannon02", 2, "SQ_POWERON")
be:sd("MODELCTRL", "g_cannon02", 3, "SQ_POWERON")
be:sd("SOUND", nil, -1, "PLAY", "ST_MACHI")
be:sd("SOUND", nil, -1, "PLAY", "AM_MACHI")
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
