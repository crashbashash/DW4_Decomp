-- matt01.lua
-- Switches the g_dconvair device on when a player enters the area, and puts it back to waiting when nobody is in it
-- any more. What the device looks like is not known; nothing here acts on the players themselves, the floor that
-- carries them is switched by matt13.lua to matt15.lua.
if be:MATisPlayer() == 1 then
    -- g_dconvair01 remembers that the device is on, so that a second player entering does not start it again.
    if g_dconvair01 ~= 1 then
        -- What one sees when it is on is not known, nor whether it belongs to the floor that carries players; no
        -- script given here shows a link.
        be:sd("MODELCTRL", "g_dconvair", 0, "SQ_SWON")
        g_dconvair01 = 1
    end
else
    be:sd("MODELCTRL", "g_dconvair", 0, "SQ_WAIT")
    g_dconvair01 = 0
end
