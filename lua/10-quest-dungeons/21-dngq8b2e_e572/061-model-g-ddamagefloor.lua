local local_0
if be:MATisPlayer() == 1 then
    g_matt03 = 1
else
    g_matt03 = 0
end
if g_matt02 == 1 or g_matt03 == 1 then
    for i = 11, 21 do
        be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/ON")
    end
else
    for i = 11, 21 do
        be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/OFF")
    end
end
