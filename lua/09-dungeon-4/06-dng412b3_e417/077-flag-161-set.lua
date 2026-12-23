-- matt14.lua
-- Runs when a player enters or leaves this area. While somebody is inside, it sets flag 161 (this area has been
-- reached). The g_dcap objects from number 18 on, flat lids that hide a part of the floor plan, are then no longer
-- placed by start.lua on later visits, nor taken away by the Trailmon ride in rid_g_dtrailmon.lua.
if be:MATisPlayer() == 1 then
    be:FLGset(161, 1)
end
