-- matt02.lua
-- Runs when a player enters or leaves this area. While somebody is in it, damage floors 8 to 13 are on and enemy
-- groups 2 and 5 are taken away; when nobody is left, the floors go off. The first time in a visit it also removes
-- the nine g_dcap objects, the lids that go too when the breakable wall is destroyed.
local local_0
if be:MATisPlayer() == 1 then
    -- The global g_dcap remembers for this visit that the lids are gone. Flag 283 (wall destroyed) is not set here.
    if g_dcap ~= 1 then
        for ramNo = 0, 8 do
            -- The g_dcap objects are flat lids over squares of the floor plan. SQ_DDMG makes them vanish.
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
        g_dcap = 1
    end
    -- Takes the living enemies away but counts them as still to come. Areas matg02 and matg05 start these groups
    -- while unfinished.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-02")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    for ramNo = 8, 13 do
        be:sd("MODELCTRL", "g_ddamagefloor", ramNo, "SETLABEL", "SQ_WAIT/ON")
    end
-- Nobody is left in the area.
else
    for ramNo = 8, 13 do
        be:sd("MODELCTRL", "g_ddamagefloor", ramNo, "SETLABEL", "SQ_WAIT/OFF")
    end
end
