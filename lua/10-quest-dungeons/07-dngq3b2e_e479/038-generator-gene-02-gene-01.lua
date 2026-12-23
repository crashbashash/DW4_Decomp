-- matg01.lua
-- When a player enters the area, starts enemy group 2, or group 1 once the right offering has been made at the
-- pedestal (flag 121), unless that group is already beaten (flags 123 and 122). It also takes groups 6, 7 and 8 away.
-- When the area is empty again, the group started here makes no more enemies.

-- Flag 121: the right offering lies on the pedestal (set by putitemyes.lua). Before that, group 2 belongs to this
-- area.
if be:FLGisOn(121) ~= 1 then
    if be:MATisPlayer() == 1 then
        -- Flag 123: group 2 is finished, which also opened door 0.
        if be:FLGisOn(123) ~= 1 then
            be:sd("GENERATER", nil, -1, "START", "GENE-02", 1)
        end
    else
        -- Nobody is in the area any more: no new enemies come, those already there stay. The last value 1 is the
        -- delay: the message is sent one frame later.
        be:sd("GENERATER", nil, -1, "STOP", "GENE-02", 1)
    end
-- After the right offering, group 1 comes here instead. Flag 122: group 1 is finished.
elseif be:MATisPlayer() == 1 then
    if be:FLGisOn(122) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-01", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-01", 1)
end
if be:MATisPlayer() == 1 then
    -- Groups of other areas: their living enemies vanish and count as still to come, so an unfinished group can be
    -- started again there.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
end
