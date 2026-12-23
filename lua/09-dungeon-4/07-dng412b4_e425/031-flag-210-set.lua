-- matt21.lua
-- Runs when a player enters or leaves this area; with somebody in it, sets flag 210 and puts the second Trailmon
-- line's variable g_r02mode to 3. The flag acts only when the stage is next entered: start.lua then no longer puts
-- out the first set of g_dcap objects, which begins with number 0 (those from 18 on depend on flag 209). They are
-- flat lids over squares of the floor plan.
if be:MATisPlayer() == 1 then
    -- Flag 210: this area has been reached. Only start.lua asks for it, so lids already standing are not removed
    -- here.
    be:FLGset(210, 1)
    -- Mode of the second Trailmon line; wat_r_drail02.lua sets it back to 0 when the rail is idle. What mode 3 stands
    -- for is not known.
    g_r02mode = 3
end
