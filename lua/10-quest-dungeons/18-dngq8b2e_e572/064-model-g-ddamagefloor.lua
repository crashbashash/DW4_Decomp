local local_0
if be:MATisPlayer() == 1 then
    g_matt06 = 1
else
    g_matt06 = 0
end
if g_matt06 == 1 or g_matt07 == 1 then
    for i = 44, 54 do
        be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/ON")
    end
else
    for i = 44, 54 do
        be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/OFF")
    end
end
