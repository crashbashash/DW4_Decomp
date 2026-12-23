-- matt13.lua
-- Runs when a player enters or leaves this area. While somebody is inside, it puts rail 1 (counted from 0) into mode
-- 3 and sets flag 160 (this area has been reached). With the flag on, start.lua no longer places the g_dcap objects
-- from number 0 on, the flat lids that hide a part of the floor plan, on later visits. Where the area lies is not
-- known.
if be:MATisPlayer() == 1 then
    -- Flag 160: this area has been reached. Only start.lua asks for it, when the stage is set up.
    be:FLGset(160, 1)
    -- The mode of rail 1; g_r01mode to g_r04mode belong to rails 0 to 3. On rail 3, mode 3 is the one in which
    -- Trailmon offers the ride back. wat_r_drail01.lua sets the mode back.
    g_r02mode = 3
end
