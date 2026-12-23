-- matt20.lua
-- Runs when a player enters or leaves this area; with somebody in it, sets flag 209 and puts the first Trailmon
-- line's variable g_r01mode to 3. The flag acts only when the stage is next entered: start.lua then no longer puts
-- out the g_dcap objects from number 18 on, flat lids over squares of the floor plan. Where the area lies is not
-- known.
if be:MATisPlayer() == 1 then
    -- Flag 209: this area has been reached. Only start.lua asks for it, so lids already standing are not removed
    -- here.
    be:FLGset(209, 1)
    -- Mode of the first Trailmon line; wat_r_drail02.lua sets it back to 0 when the rail is idle. What mode 3 stands
    -- for is not known.
    g_r01mode = 3
end
