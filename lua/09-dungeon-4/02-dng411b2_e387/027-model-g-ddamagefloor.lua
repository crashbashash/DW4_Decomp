local local_0
if be:MATisPlayer() == 1 then
    for i = 6, 9 do
        be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/ON")
    end
else
    for i = 6, 9 do
        be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/OFF")
    end
end
