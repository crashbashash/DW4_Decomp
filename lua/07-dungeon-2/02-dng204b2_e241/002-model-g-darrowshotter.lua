-- matt02.lua
-- Once flag 148 (set when box group 2 is finished) is on, starts arrow shooter 0 when a player is in the area and
-- stops it when nobody is.
if be:FLGisOn(148) == 1 then
    if be:MATisPlayer() == 1 then
        be:sd("MODELCTRL", "g_darrowshotter", 0, "SQ_POWERON")
    else
        be:sd("MODELCTRL", "g_darrowshotter", 0, "SQ_POWEROF")
    end
end
