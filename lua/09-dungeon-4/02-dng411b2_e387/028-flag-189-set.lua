-- matt04.lua
-- Runs when a player enters or leaves this area. The first time somebody is in it, the g_dcap objects 2 to 5, flat
-- lids that hide four neighbouring squares of the floor plan, vanish for good: flag 189 (lids 2 to 5 removed) is set,
-- and the stage's start script puts them there only while it is off. What lies under them and where the area is are
-- not shown by the scripts.
local local_0
if be:MATisPlayer() == 1 and be:FLGisOn(189) ~= 1 then
    -- Copies 2 to 5 are this area's lids. Copies 0 and 1 belong to the breakable wall and depend on flag 133 instead.
    for ramNo = 2, 5 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
    -- Lids 2 to 5 removed: start.lua leaves them out on later visits, and this area does nothing more.
    be:FLGset(189, 1)
end
