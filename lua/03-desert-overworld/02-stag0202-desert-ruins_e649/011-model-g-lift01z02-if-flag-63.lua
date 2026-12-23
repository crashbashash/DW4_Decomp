-- gene02.lua
-- Runs when enemy group 2 is finished. With flag 63 off (the visit with Arachnemon) it acts only at the second call
-- and switches on copy 2 of lift 1; with flag 63 on (the visit with the SkullGrey boss) it switches on lift 3 at
-- once, and the wall at the lift goes a little later. Which enemies group 2 has and where the lifts lead is not shown
-- in the scripts.

-- Flag 63 off: boot.lua has loaded Arachnemon for this visit; on: SkullGrey.
if be:FLGisOn(63) == 0 then
    -- g_IFLG07 remembers the first call. Here gene02 must be called twice; what the other call stands for is not
    -- known.
    if g_IFLG07 ~= 1 then
        g_IFLG07 = 1
    elseif g_IFLG07 == 1 then
        be:sd("MODELCTRL", "g_lift01z02", 2, "SQ_SWON", 60)
        -- The wall goes three seconds after the call, two seconds after the lift is told to start.
        be:sd("HITLANDMODEL", "hitlift012", 0, "OFFHIT", 180)
    end
elseif be:FLGisOn(63) == 1 then
    -- Lift 3 consists of three models. mata05.lua switches it off again and closes its wall when the boss fight
    -- starts.
    be:sd("MODELCTRL", "g_lift03z02", 0, "SQ_SWON", 30)
    be:sd("MODELCTRL", "g_lift03az02", 0, "SQ_SWON")
    be:sd("MODELCTRL", "g_lift03bz02", 0, "SQ_SWON", 30)
    be:sd("HITLANDMODEL", "hitlift030", 0, "OFFHIT", 150)
end
