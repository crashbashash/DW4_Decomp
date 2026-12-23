-- start.lua
-- Sets up the stage once its files are loaded: players, cannons, levers, gates, blocks, starship and music. Gates are
-- closed unless levers opened them (flags 71 and 72), the quest under way needs them (flags 376 to 381), or, with no
-- quest under way, a flag from 469 to 474 opens them.
funcStartLayerSet()
-- Light colours, unless the light setting in the options is 0.
if be:SYSgetLightMode() ~= 0 then
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape1/V<0.0,0.0,0.0>/V<1.0,1.1,0.85>/V<1.0,1.1,0.85>")
    be:sd("LIGHTCTRL", nil, -1, "SETCOLOR", "Z0101Light0Shape2/V<0.2,0.15,0.3>/V<0.0,0.0,0.0>/V<0.0,0.0,0.0>")
end
-- The areas on the ground are paused, so that exits do not react during the set-up.
be:sd("MATCTRL", nil, -1, "PAUSE")
funcPlayerSet()
-- Entrance 0 is the usual one, 3 the way back by the return gate: there the players start hidden. At the others they
-- stand waiting.
if be:PLAYERgetPos() == 0 then
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
elseif be:PLAYERgetPos() == 3 then
    be:sd("PLAYER", nil, -1, "SQ_HIDE")
else
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT")
    be:sd("PLAYER", nil, -1, "SQ_DEMOWAIT", 1)
end
-- Two texts that say a quest has failed. They are only named here, not shown.
mswk61097 = "TALKFONT01/font00/I<42>"
mswk61090 = "TALKFONT01/font00/I<43>"
-- Four g_bossymbolz04 objects, which players can destroy, then twelve cannons of the first kind and four of the
-- second.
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
-- Ten gates of two kinds. Each has an invisible wall of its own number, such as hitdgate01z040 for gate 0 of the
-- first kind.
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
-- Levers 0 and 3 together open gate 0 of the second kind, levers 1 and 2 open its gate 1.
be:sd("MODELCTRL", "g_lever01z04", 0, "GENERATE", "V<335,50,-85>/V<0,0,0>")
be:sd("MODELCTRL", "g_lever01z04", 1, "GENERATE", "V<285,50,-85>/V<0,0,0>")
be:sd("MODELCTRL", "g_lever01z04", 2, "GENERATE", "V<335,50,285>/V<0,180,0>")
be:sd("MODELCTRL", "g_lever01z04", 3, "GENERATE", "V<285,50,285>/V<0,180,0>")
be:sd("MODELCTRL", "g_popblockz04", 0, "GENERATE", "V<60,-30,100>/V<0,0,0>")
be:sd("MODELCTRL", "g_popblockz04", 1, "GENERATE", "V<-170,-30,100>/V<0,0,0>")
-- Eight blocks start lowered, at height 0 and with their hit models off. Raised means height 20 with the hit model
-- on.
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
-- Entryway, ship and rings for the boarding scene of mate00.lua.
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
-- What flag 0 stands for is not known; no script of this stage asks for it.
be:FLGset(0, 1)
-- Places the recorders one can talk to.
be:DMsetLua("startnpc.lua")
be:DMrun()
-- The usual state: blocks 0 and 1 raised, all gates impassable. The conditions below change it.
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
-- The party has key items 9 and 10, the two ID passes for the ship: flag 905 (city entryway state) is set and the
-- entryway is on already.
if be:SYSctlFlagFolder("IS", 9) == 1 and be:SYSctlFlagFolder("IS", 10) == 1 then
    be:FLGset(905, 1)
    be:sd("MODELCTRL", "g_entrywayz04", 0, "SQ_SILENTON")
end
-- Flag 71: levers 0 and 3 were pulled earlier. Their gate stands open and block 2 is raised.
if be:FLGisOn(71) == 1 then
    be:sd("MODELCTRL", "g_lever01z04", 0, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_lever01z04", 3, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_dgate02z04", 0, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "hitdgate02z040", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_upblockz04", 2, "MOVETRANS", "V<80,20,240>/V<0,0,0>")
    be:sd("HITLANDMODEL", "hitupblockz042", 0, "ONHIT")
end
-- Flag 72: the same for levers 1 and 2, their gate and block 3.
if be:FLGisOn(72) == 1 then
    be:sd("MODELCTRL", "g_lever01z04", 1, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_lever01z04", 2, "SQ_SILENTON")
    be:sd("MODELCTRL", "g_dgate02z04", 1, "SQ_SILENTON")
    be:sd("HITLANDMODEL", "hitdgate02z041", 0, "OFFHIT")
    be:sd("MODELCTRL", "g_upblockz04", 3, "MOVETRANS", "V<-190,20,-40>/V<0,0,0>")
    be:sd("HITLANDMODEL", "hitupblockz043", 0, "ONHIT")
end
-- Any of the six quests under way: g_cytelep1 appears in the middle and is switched on, and pop block 0 lets players
-- pass. Otherwise both pop blocks stop them.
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
-- Quest Barbarian Cave: gate 1 of the first kind is open and block 4 near it raised. As in every quest, blocks 0 and
-- 1 are lowered.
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
-- Quest Undead Yard: gate 3 of the second kind is open and block 4 raised, but only until flag 385 (the middle of
-- this quest) is set.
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
-- Quest Forbidden Shrine: gate 0 of the first kind and block 5, until flag 386 (the middle of this quest) is set.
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
-- Quest Captive Dungeon: gate 2 of the second kind and block 5, until flag 387 (the middle of this quest) is set.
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
-- Quest Trader Hall: gate 5 of the second kind and block 6; no flag closes this gate again.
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
-- Quest Dungeon of Doom: gate 3 of the first kind and block 6, until flag 389 (the middle of this quest) is set.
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
-- With no quest under way, a quest board reward opens gate 4 of the second kind and raises block 7: flag 469 on
-- normal, 471 on hard, 473 on very hard.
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
-- The same for gate 2 of the first kind with flags 470, 472 and 474, one per difficulty. What these three stand for
-- is not known.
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
-- All sixteen cannons begin to work.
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
-- The music and the background sound of the city.
be:sd("SOUND", nil, -1, "PLAY", "ST_MACHI")
be:sd("SOUND", nil, -1, "PLAY", "AM_MACHI")
-- The picture is made dark at once, and the players' status panels are created.
be:sd("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BLOUT00")
funcPlayerStatusGenerate()
