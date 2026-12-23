-- gene05.lua
-- Runs when enemy group 5 is finished and acts at the second call, if any player still has HP. Switches on lifts 1
-- (copy 2), 3 and 4, opens their walls and clears flag 63, so the SkullGrey boss fight is no longer offered. It also
-- sets the next of flags 368, 369 and 370, which count how often this was done, up to three; no script of this stage
-- asks for them.
local local_0
-- Adds up the HP of all who play. 0 means that the whole party has fallen: then no lift starts and flag 63 stays as
-- it is.
local total = 0
for playerIndex = 0, 3 do
    if be:SYSisJoinPlayer(playerIndex) == 1 then
        total = total + be:SYSctlPlayer("HP", "GETHP", playerIndex, 0)
    end
end
if total ~= 0 then
    -- g_IFLG08 remembers the first call; only the second one opens the way. What the two calls stand for is not
    -- known.
    if g_IFLG08 ~= 1 then
        g_IFLG08 = 1
    elseif g_IFLG08 == 1 then
        -- Lift 3, which mata05.lua switched off for the boss fight, runs again; its wall goes after three seconds.
        be:sd("MODELCTRL", "g_lift03z02", 0, "SQ_SWON", 60)
        be:sd("MODELCTRL", "g_lift03az02", 0, "SQ_SWON")
        be:sd("MODELCTRL", "g_lift03bz02", 0, "SQ_SWON")
        be:sd("HITLANDMODEL", "hitlift030", 0, "OFFHIT", 180)
        -- Lift 4 and copy 2 of lift 1 are switched on in the same way. Where the lifts lead is not shown in the
        -- scripts.
        be:sd("MODELCTRL", "g_lift04z02", 0, "SQ_SWON", 60)
        be:sd("HITLANDMODEL", "hitlift040", 0, "OFFHIT", 180)
        be:sd("MODELCTRL", "g_lift01z02", 2, "SQ_SWON", 60)
        be:sd("HITLANDMODEL", "hitlift012", 0, "OFFHIT", 180)
        -- Flag 63 on brings SkullGrey into this stage and lets mata05.lua start his fight. Off: Arachnemon is loaded
        -- next time.
        be:FLGset(63, 0)
        -- Flags 368, 369, 370 are filled in this order, one each time; after the third nothing more is counted. What
        -- the count is used for elsewhere is not known here.
        if be:FLGisOn(368) == 0 then
            be:FLGset(368, 1)
        elseif be:FLGisOn(369) == 0 and be:FLGisOn(368) == 1 then
            be:FLGset(369, 1)
        elseif be:FLGisOn(370) == 0 and be:FLGisOn(369) == 1 and be:FLGisOn(368) == 1 then
            be:FLGset(370, 1)
        end
    end
else
end
