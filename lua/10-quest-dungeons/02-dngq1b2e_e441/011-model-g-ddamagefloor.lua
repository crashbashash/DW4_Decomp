-- matt01.lua
-- On difficulty 2 only, switches the six damage floors on while a player is in the area and off when nobody is there.
if be:SYSgetDifficulty() == 2 then
    local local_0
    if be:MATisPlayer() == 1 then
        for i = 0, 5 do
            be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/ON")
        end
    else
        for i = 0, 5 do
            be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/OFF")
        end
    end
end
